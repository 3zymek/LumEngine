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

#include "Scene/Format/FormatTypes.hpp"
#include "Core/Utils/Result.hpp"

namespace lum::fmt {

	/* @brief Splits raw file content into a sequence of tokens for parsing.
	* Used as the first stage of the .lsc and .lmt file parsing pipeline.
	*/
	class Tokenizer {
	public:

		Tokenizer() = default;

		/* @brief Tokenizes the given string into a flat token list.
		* @param str Raw file content to tokenize.
		*/
		LUM_NODISCARD Result<std::vector<Token>> Tokenize(StringView content, const Path& filePath);

		/* @brief Returns the token list produced by the last Tokenize call. */
		std::vector<Token>& GetTokens() noexcept { return m_Tokens; }

	private:

		std::vector<Token> m_Tokens{};

	};

} // namespace lum::fmt
