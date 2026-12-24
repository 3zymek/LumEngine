//========= Copyright (C) 2025-present 3zymek, MIT License ============//
//
// Purpose: Tokenizer for .lsc and .lmt format files.
//
//=============================================================================//

#include "Scene/Format/Tokenizer.hpp"

namespace lum::fmt {

	Result<std::vector<Token>> Tokenizer::Tokenize(StringView content, const Path& filePath) {

		m_Tokens.clear();

		usize pos = 0;
		uint32 line = 1;

		while (pos < content.size()) {

			const char c = content[pos];

			//=====================================================
			// Whitespace
			//=====================================================

			if (c == '\n') {
				++line;
				++pos;
				continue;
			}

			if (isspace(static_cast<unsigned char>(c))) {
				++pos;
				continue;
			}

			//=====================================================
			// Comment
			//=====================================================

			if (c == '/' &&
				pos + 1 < content.size() &&
				content[pos + 1] == '/') {

				pos += 2;

				while (pos < content.size() && content[pos] != '\n')
					++pos;

				continue;
			}

			//=====================================================
			// String
			//=====================================================

			if (c == '"') {

				++pos;

				String value;
				const uint32 tokenLine = line;

				while (pos < content.size() && content[pos] != '"') {

					if (content[pos] == '\n') {
						LUM_LOG_ERROR(
							"Unterminated string at line {} in file {}",
							tokenLine,
							filePath.ToString().c_str()
						);
						return Result<std::vector<Token>>::Failure("Unterminated string at line " + std::to_string(tokenLine) + " in file " + filePath.ToString());
					}

					value += content[pos++];
				}

				if (pos >= content.size()) {
					LUM_LOG_ERROR(
						"Unterminated string at line {} in file {}",
						tokenLine,
						filePath.ToString().c_str()
					);
					return Result<std::vector<Token>>::Failure("Unterminated string at line " + std::to_string(tokenLine) + " in file " + filePath.ToString());
				}

				++pos;

				m_Tokens.push_back(
					{ tokenLine, TokenType::String, value, filePath }
				);

				continue;
			}

			//=====================================================
			// Component
			//=====================================================

			if (c == '@') {

				++pos;

				String value;

				while (pos < content.size() &&
					(isalpha(static_cast<unsigned char>(content[pos])) ||
						content[pos] == '_')) {

					value += content[pos++];
				}

				if (value.empty()) {
					LUM_LOG_ERROR(
						"Component name expected at line {} in file {}",
						line,
						filePath.ToString().c_str()
					);
					return Result<std::vector<Token>>::Failure("Component name expected at line " + std::to_string(line) + " in file " + filePath.ToString());
				}

				m_Tokens.push_back(
					{ line, TokenType::Component, value, filePath }
				);

				continue;
			}

			//=====================================================
			// Identifier / Parameter
			//=====================================================

			if (isalpha(static_cast<unsigned char>(c))) {

				String value{};

				while (pos < content.size() &&
					(isalpha(static_cast<unsigned char>(content[pos])) ||
						content[pos] == '_')) {

					value += content[pos++];
				}

				if (pos < content.size() && content[pos] == ':') {

					m_Tokens.push_back(
						{ line, TokenType::Parameter, value, filePath }
					);

					m_Tokens.push_back(
						{ line, TokenType::Colon, ":", filePath }
					);

					++pos;

				}
				else {

					m_Tokens.push_back(
						{ line, TokenType::Identifier, value, filePath }
					);
				}

				continue;
			}

			//=====================================================
			// Number
			//=====================================================

			if (isdigit(static_cast<unsigned char>(c)) || c == '-') {

				const usize start = pos;

				if (content[pos] == '-')
					++pos;

				bool hasDigits = false;
				bool hasDecimalPoint = false;

				while (pos < content.size()) {

					const char numberChar = content[pos];

					if (isdigit(static_cast<unsigned char>(numberChar))) {
						hasDigits = true;
						++pos;
						continue;
					}

					if (numberChar == '.' && !hasDecimalPoint) {
						hasDecimalPoint = true;
						++pos;
						continue;
					}

					break;
				}

				if (!hasDigits) {

					LUM_LOG_ERROR(
						"Invalid number at line {} in file {}",
						line,
						filePath.ToString()
					);

					return Result<std::vector<Token>>::Failure("Invalid number at line " + std::to_string(line) + " in file " + filePath.ToString());
				}

				if (pos < content.size() &&
					(isalpha(static_cast<unsigned char>(content[pos])) ||
						content[pos] == '.')) {

					LUM_LOG_ERROR(
						"Invalid number token '{}' at line {} in file {}",
						String(content.substr(start, pos - start)),
						line,
						filePath.ToString()
					);

					return Result<std::vector<Token>>::Failure("Invalid number token '" + String(content.substr(start, pos - start)) + "' at line " + std::to_string(line) + " in file " + filePath.ToString());
				}

				m_Tokens.push_back(
					{
						line,
						TokenType::Number,
						String(content.substr(start, pos - start)),
						filePath
					}
				);

				continue;
			}

			//=====================================================
			// Single-character tokens
			//=====================================================

			switch (c) {

			case '{':
				m_Tokens.push_back(
					{ line, TokenType::LBracket, "{", filePath }
				);
				break;

			case '}':
				m_Tokens.push_back(
					{ line, TokenType::RBracket, "}", filePath }
				);
				break;

			case '[':
				m_Tokens.push_back(
					{ line, TokenType::LSquareBracket, "[", filePath }
				);
				break;

			case ']':
				m_Tokens.push_back(
					{ line, TokenType::RSquareBracket, "]", filePath }
				);
				break;

			case ':':
				m_Tokens.push_back(
					{ line, TokenType::Colon, ":", filePath }
				);
				break;

			case ',':
				// Commas are ignored.
				++pos;
				continue;

			default:

				LUM_LOG_ERROR(
					"Unknown character '{}' at line {} in file {}",
					c,
					line,
					filePath.ToString()
				);

				return Result<std::vector<Token>>::Failure("Unknown character '" + String(1, c) + "' at line " + std::to_string(line) + " in file " + filePath.ToString());
			}

			++pos;
		}
		return Result<std::vector<Token>>::Success(m_Tokens);
	}

} // namespace lum::fmt
