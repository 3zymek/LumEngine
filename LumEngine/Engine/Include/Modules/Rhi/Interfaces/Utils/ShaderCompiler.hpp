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
#pragma once

#include <vector>
#include <slang/slang.h>
#include <slang/slang-com-ptr.h>

#include "Core/CoreTypes.hpp"
#include "Core/Utils/Result.hpp"
#include "Platform/FileSystem/Path.hpp"

namespace lum::rhi {

	// Compiled shader bytecode and the entry point used to produce it.
	struct CompiledShader {
		std::vector<uint8> m_Bytecode{};
		String m_EntryPoint{};
	};

	struct CompileContext {
		friend class ShaderCompiler;
	private:
		Slang::ComPtr<slang::ISession> m_Session{};
	};

	// Output format requested from the shader compiler.
	enum class ShaderTarget : uint8 {
		None = 0U, // No target format has been selected.
		SPIRV, // Portable intermediate representation used by Vulkan.
		DXIL // DirectX intermediate language used by Direct3D.
	};

	struct CompileContextCreateInfo {

		ShaderTarget m_TargetFormat = ShaderTarget::None;

	};

	struct CompileShaderFileInfo {

		CompileContext m_Context{};
		String m_EntryPoint{};
		Path m_ShaderPath{};

	};

	// Compiles shader source files for a selected backend target.
	class ShaderCompiler {
	public:

		void Initialize();
		auto CreateCompileContext(const CompileContextCreateInfo& info) const -> Result<CompileContext>;
		auto CompileShader(const CompileShaderFileInfo& info) const -> CompiledShader;

	private:

		Slang::ComPtr<slang::IGlobalSession> m_Session{};

		Result<String> read_shader_file(const Path& path) const;

	};

} // namespace lum::rhi
