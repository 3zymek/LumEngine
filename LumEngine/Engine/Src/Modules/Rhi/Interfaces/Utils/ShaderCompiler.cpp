/*******************************************************/
/* /                                                 \ */
/*|-------------------|LumEngine|---------------------|*/
/*|            Cross-Platform Game Engine             |*/
/*|===================================================|*/
/*|                    GitHub:                        |*/
/*|       https://github.com/3zymek/LumEngine         |*/
/*|                                                   |*/
/*|        Copyright (c) 2025-present 3zymek          |*/
/*|          Licensed under the MIT License           |*/
/* \                                                 / */
/*******************************************************/
#include "Core/CorePch.hpp"

// Header impl file
#include "Rhi/Interfaces/Utils/ShaderCompiler.hpp"

#include "Core/Utils/Assert.hpp"
#include "Platform/FileSystem/FileSystem.hpp"

namespace lum::rhi {

	void ShaderCompiler::Initialize( ) {

		auto result = slang::createGlobalSession( m_Session.writeRef( ) );
		LUM_ASSERT( SLANG_SUCCEEDED( result ), "Failed to initialize SlangC" );

	}

	auto ShaderCompiler::CreateCompileContext( const CompileContextCreateInfo& info ) const -> Result<CompileContext> {

		LUM_ASSERT(
			info.m_TargetFormat != ShaderTarget::None,
			"CreateCompileContext: Target format is set to None which is invalid"
		);

		LUM_ASSERT(
			m_Session != nullptr,
			"CreateCompileContext: ShaderCompiler not initialized."
		);

		std::vector<slang::CompilerOptionEntry> entries{};
		slang::TargetDesc targetDesc{};

		if (info.m_TargetFormat == ShaderTarget::SPIRV) {
			
			targetDesc.format = SLANG_SPIRV;
			targetDesc.profile = m_Session->findProfile( "spirv_1_5" );

			slang::CompilerOptionEntry entry{};
			entry.name = slang::CompilerOptionName::VulkanUseEntryPointName;
			entry.value.kind = slang::CompilerOptionValueKind::Int;
			entry.value.intValue0 = 1;
			entries.push_back( entry );

		}
		else if (info.m_TargetFormat == ShaderTarget::DXIL) {
			targetDesc.format = SLANG_SPIRV;
			targetDesc.profile = m_Session->findProfile( "sm_6_0" );
		}

		if (!entries.empty( )) {
			targetDesc.compilerOptionEntries = entries.data( );
			targetDesc.compilerOptionEntryCount = entries.size( );
		}

		slang::SessionDesc desc{};
		desc.targets = &targetDesc;
		desc.targetCount = 1;
		// Engine Matrix4 data is stored column-major; match it in shader buffers.
		desc.defaultMatrixLayoutMode = SLANG_MATRIX_LAYOUT_COLUMN_MAJOR;

		CompileContext ctx{};
		auto result = m_Session->createSession( desc, ctx.m_Session.writeRef( ) );

		if (SLANG_FAILED( result ) || !ctx.m_Session) {
			return Result<CompileContext>::Failure( "Couldn't create SlangC session." );
		}

		return ctx;

	}

	auto ShaderCompiler::CompileShader( const CompileShaderFileInfo& info ) const -> CompiledShader {

		LUM_ASSERT(
			info.m_Context.m_Session != nullptr,
			"CompileShader: Invalid ShaderCompileContext"
		);
		auto& session = info.m_Context.m_Session;

		LUM_ASSERT(
			m_Session != nullptr,
			"CompileShader: ShaderCompiler not initialized"
		);

		/*
		const usize entryPointCount = info.m_EntryPoints.size( );
		LUM_ASSERT(
			entryPointCount != 0,
			"CompileShader: None entry points given"
		);
		*/

		auto content = read_shader_file( info.m_ShaderPath );

		if (!content) {
			LUM_LOG_ERROR(
				"CompileShader: '{}' shader: \n{}",
				info.m_ShaderPath.Filename( ).ToString( ),
				content.GetError( )
			);
			return {};
		}

		Slang::ComPtr<slang::IBlob> diagnostics{};

		slang::IModule* module = session->loadModuleFromSourceString(
			ToLower( info.m_ShaderPath.Filename( ).ToString( ) ).c_str( ),
			info.m_ShaderPath.ToString( ).c_str( ),
			content.ValueRef( ).c_str( ),
			diagnostics.writeRef( )
		);

		if (diagnostics && diagnostics->getBufferSize( ) > 0) {
			const char* msg = static_cast<const char*>(diagnostics->getBufferPointer( ));

			LUM_LOG_WARN(
				"CompileShader: '{}' shader : \n{}",
				info.m_ShaderPath.Filename( ).ToString( ),
				msg
			);
		}
		diagnostics = nullptr;

		if (!module) {
			LUM_LOG_ERROR(
				"CompileShader: Failed to compile '{}' shader",
				info.m_ShaderPath.Filename( ).ToString( )
			);
			return {};
		}

		Slang::ComPtr<slang::IEntryPoint> entryPoint{};
		auto res = module->findEntryPointByName(
			info.m_EntryPoint.c_str( ),
			entryPoint.writeRef( )
		);
		if (SLANG_FAILED( res ) || !entryPoint) {
			LUM_LOG_ERROR(
				"CompileShader: Failed to find entry point '{}' in shader '{}'",
				info.m_EntryPoint,
				info.m_ShaderPath.ToString( )
			);
			return {};
		}

		/*
		std::vector<Slang::ComPtr<slang::IEntryPoint>> entryPoints{};
		entryPoints.resize( info.m_EntryPoints.size( ) );

		for (usize i = 0; i < info.m_EntryPoints.size( ); i++) {
			auto res = module->findEntryPointByName(
				info.m_EntryPoints[ i ].c_str( ),
				entryPoints[ i ].writeRef( )
			);
			if (SLANG_FAILED( res ) || !entryPoints[ i ]) {
				LUM_LOG_ERROR(
					"CompileShader: Failed to find entry point '{}' in shader '{}'",
					info.m_EntryPoints[ i ],
					info.m_ShaderPath.ToString( )
				);
				return {};
			}
		}
		*/

		slang::IComponentType* components[ 2 ]{ module, entryPoint.get( ) };

		/*
		std::vector<slang::IComponentType*> components{};
		components.reserve( 1 + entryPoints.size( ) );
		components.push_back( module );

		for (auto& ep : entryPoints) {
			components.push_back( ep.get( ) );
		}
		*/

		Slang::ComPtr<slang::IComponentType> program{};

		res = session->createCompositeComponentType(
			components,
			2,
			program.writeRef( ),
			diagnostics.writeRef( )
		);
		if (SLANG_FAILED( res ) || !program) {
			if (diagnostics && diagnostics->getBufferSize( ) > 0) {
				LUM_LOG_ERROR( "CompileShader: Composite error: '{}'", static_cast<const char*>(diagnostics->getBufferPointer( )) );
			}
			return {};
		}

		Slang::ComPtr<slang::IComponentType> linkedProgram{};
		diagnostics = nullptr;

		res = program->link( linkedProgram.writeRef( ), diagnostics.writeRef( ) );

		if (SLANG_FAILED( res ) || !linkedProgram) {
			if (diagnostics && diagnostics->getBufferSize( ) > 0) {
				LUM_LOG_ERROR( "CompileShader: Link error '{}'", static_cast<const char*>(diagnostics->getBufferPointer( )) );
			}
			return {};
		}

		const SlangInt targetIndex = 0;
		const SlangInt entryPointIndex = 0;

		Slang::ComPtr<slang::IBlob> codeBlob{};
		diagnostics = nullptr;

		res = linkedProgram->getEntryPointCode(
			entryPointIndex,
			targetIndex,
			codeBlob.writeRef( ),
			diagnostics.writeRef( )
		);

		if (SLANG_FAILED( res ) || !codeBlob) {
			if (diagnostics && diagnostics->getBufferSize( ) > 0) {
				LUM_LOG_ERROR(
					"CompileShader: Codegen error for entry point '{}': {}",
					info.m_EntryPoint,
					static_cast<const char*>(diagnostics->getBufferPointer( ))
				);
			}
			return {};
		}

		const uint8* data = static_cast<const uint8*>(codeBlob->getBufferPointer( ));
		const usize size = codeBlob->getBufferSize( );

		CompiledShader compiledShader{};
		compiledShader.m_Bytecode = std::vector<uint8>( data, data + size );
		compiledShader.m_EntryPoint = info.m_EntryPoint;

		/*
		std::vector<CompiledShader> compiledShaders{};
		compiledShaders.resize( entryPoints.size( ) );

		for (usize i = 0; i < entryPoints.size( ); i++) {

			Slang::ComPtr<slang::IBlob> codeBlob{};
			diagnostics = nullptr;

			res = linkedProgram->getEntryPointCode(
				static_cast<SlangInt>( i ),
				targetIndex,
				codeBlob.writeRef( ),
				diagnostics.writeRef( )
			);

			if (SLANG_FAILED( res ) || !codeBlob) {
				if (diagnostics && diagnostics->getBufferSize( ) > 0) {
					LUM_LOG_ERROR(
						"CompileShader: Codegen error for entry point '{}' (index {}): {}",
						info.m_EntryPoints[ i ],
						i,
						static_cast<const char*>(diagnostics->getBufferPointer( ))
					);
				}
				return {};
			}

			const uint8* data = static_cast<const uint8*>(codeBlob->getBufferPointer( ));
			const usize size = codeBlob->getBufferSize( );

			auto& shader = compiledShaders[ i ];
			shader.m_Bytecode = std::vector<uint8>( data, data + size );
			shader.m_EntryPoint = info.m_EntryPoints[ i ];

		}

		return compiledShaders;
		*/

		return compiledShader;

	}

	Result<String> ShaderCompiler::read_shader_file( const Path& path ) const {

		if (!FileSystem::Exists( path )) {
			return Result<String>::Failure( "Shader file doesn't exists" );
		}

		return FileSystem::ReadAllText( path );

	}

} // namespace lum::rhi
