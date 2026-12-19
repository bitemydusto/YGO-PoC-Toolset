#include "Json.h"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace Browser::Json
{
	namespace
	{
		const Value gNull;
		const std::string gEmpty;

		struct Parser
		{
			const std::string& text;
			size_t pos = 0;
			int depth = 0;

			void SkipSpace()
			{
				while (pos < text.size() && (text[pos] == ' ' || text[pos] == '\t' || text[pos] == '\n' || text[pos] == '\r')) pos++;
			}
			bool Consume(char c)
			{
				SkipSpace();
				if (pos < text.size() && text[pos] == c) { pos++; return true; }
				return false;
			}
			bool Literal(const char* word)
			{
				size_t len = strlen(word);
				if (text.compare(pos, len, word) != 0) return false;
				pos += len;
				return true;
			}
			static void AppendUtf8(std::string& out, uint32_t cp)
			{
				if (cp < 0x80) out.push_back((char)cp);
				else if (cp < 0x800) { out.push_back((char)(0xC0 | (cp >> 6))); out.push_back((char)(0x80 | (cp & 0x3F))); }
				else if (cp < 0x10000) { out.push_back((char)(0xE0 | (cp >> 12))); out.push_back((char)(0x80 | ((cp >> 6) & 0x3F))); out.push_back((char)(0x80 | (cp & 0x3F))); }
				else { out.push_back((char)(0xF0 | (cp >> 18))); out.push_back((char)(0x80 | ((cp >> 12) & 0x3F))); out.push_back((char)(0x80 | ((cp >> 6) & 0x3F))); out.push_back((char)(0x80 | (cp & 0x3F))); }
			}
			bool Hex4(uint32_t& out)
			{
				if (pos + 4 > text.size()) return false;
				out = 0;
				for (int i = 0; i < 4; i++)
				{
					char c = text[pos++];
					out <<= 4;
					if (c >= '0' && c <= '9') out |= c - '0';
					else if (c >= 'a' && c <= 'f') out |= c - 'a' + 10;
					else if (c >= 'A' && c <= 'F') out |= c - 'A' + 10;
					else return false;
				}
				return true;
			}
			bool ParseString(std::string& out)
			{
				if (pos >= text.size() || text[pos] != '"') return false;
				pos++;
				while (pos < text.size())
				{
					char c = text[pos++];
					if (c == '"') return true;
					if (c != '\\') { out.push_back(c); continue; }
					if (pos >= text.size()) return false;
					char e = text[pos++];
					switch (e)
					{
					case '"': out.push_back('"'); break;
					case '\\': out.push_back('\\'); break;
					case '/': out.push_back('/'); break;
					case 'b': out.push_back('\b'); break;
					case 'f': out.push_back('\f'); break;
					case 'n': out.push_back('\n'); break;
					case 'r': out.push_back('\r'); break;
					case 't': out.push_back('\t'); break;
					case 'u':
					{
						uint32_t cp;
						if (!Hex4(cp)) return false;
						if (cp >= 0xD800 && cp <= 0xDBFF && pos + 6 <= text.size() && text[pos] == '\\' && text[pos + 1] == 'u')
						{
							pos += 2;
							uint32_t low;
							if (!Hex4(low)) return false;
							cp = 0x10000 + ((cp - 0xD800) << 10) + (low - 0xDC00);
						}
						AppendUtf8(out, cp);
						break;
					}
					default: return false;
					}
				}
				return false;
			}
			bool ParseValue(Value& out)
			{
				if (++depth > 32) return false;
				SkipSpace();
				if (pos >= text.size()) return false;

				bool ok = false;
				char c = text[pos];
				if (c == '{')
				{
					pos++;
					out = Value::MakeObject();
					if (Consume('}')) ok = true;
					else
					{
						while (true)
						{
							SkipSpace();
							std::string key;
							Value item;
							if (!ParseString(key) || !Consume(':') || !ParseValue(item)) break;
							out.Set(key, std::move(item));
							if (Consume(',')) continue;
							ok = Consume('}');
							break;
						}
					}
				}
				else if (c == '[')
				{
					pos++;
					out = Value::MakeArray();
					if (Consume(']')) ok = true;
					else
					{
						while (true)
						{
							Value item;
							if (!ParseValue(item)) break;
							out.Push(std::move(item));
							if (Consume(',')) continue;
							ok = Consume(']');
							break;
						}
					}
				}
				else if (c == '"')
				{
					std::string s;
					ok = ParseString(s);
					if (ok) out = Value(std::move(s));
				}
				else if (Literal("true")) { out = Value(true); ok = true; }
				else if (Literal("false")) { out = Value(false); ok = true; }
				else if (Literal("null")) { out = Value(); ok = true; }
				else
				{
					size_t start = pos;
					while (pos < text.size() && (isdigit((unsigned char)text[pos]) || text[pos] == '-' || text[pos] == '+' || text[pos] == '.' || text[pos] == 'e' || text[pos] == 'E')) pos++;
					if (pos > start)
					{
						char* end = nullptr;
						std::string number = text.substr(start, pos - start);
						double d = strtod(number.c_str(), &end);
						ok = end && *end == '\0';
						if (ok) out = Value(d);
					}
				}
				depth--;
				return ok;
			}
		};

		void DumpString(std::string& out, const std::string& s)
		{
			out.push_back('"');
			for (unsigned char c : s)
			{
				switch (c)
				{
				case '"': out += "\\\""; break;
				case '\\': out += "\\\\"; break;
				case '\n': out += "\\n"; break;
				case '\r': out += "\\r"; break;
				case '\t': out += "\\t"; break;
				default:
					if (c < 0x20)
					{
						char buffer[8];
						snprintf(buffer, sizeof(buffer), "\\u%04x", c);
						out += buffer;
					}
					else out.push_back((char)c);
				}
			}
			out.push_back('"');
		}
	}

	const std::string& Value::AsString() const
	{
		return type == Type::String ? string : gEmpty;
	}
	const Value& Value::operator[](const std::string& key) const
	{
		if (type != Type::Object) return gNull;
		auto it = object.find(key);
		return it == object.end() ? gNull : it->second;
	}
	Value& Value::Set(const std::string& key, Value value)
	{
		if (type != Type::Object) { *this = MakeObject(); }
		return object[key] = std::move(value);
	}

	std::string Value::Dump() const
	{
		std::string out;
		DumpTo(out);
		return out;
	}
	void Value::DumpTo(std::string& out) const
	{
		switch (type)
		{
		case Type::Null: out += "null"; break;
		case Type::Bool: out += boolean ? "true" : "false"; break;
		case Type::Number:
		{
			char buffer[32];
			if (std::floor(number) == number && std::fabs(number) < 1e15) snprintf(buffer, sizeof(buffer), "%lld", (long long)number);
			else snprintf(buffer, sizeof(buffer), "%.17g", number);
			out += buffer;
			break;
		}
		case Type::String: DumpString(out, string); break;
		case Type::Array:
		{
			out.push_back('[');
			for (size_t i = 0; i < array.size(); i++)
			{
				if (i) out.push_back(',');
				array[i].DumpTo(out);
			}
			out.push_back(']');
			break;
		}
		case Type::Object:
		{
			out.push_back('{');
			bool first = true;
			for (const auto& [key, value] : object)
			{
				if (!first) out.push_back(',');
				first = false;
				DumpString(out, key);
				out.push_back(':');
				value.DumpTo(out);
			}
			out.push_back('}');
			break;
		}
		}
	}

	bool Parse(const std::string& text, Value& out)
	{
		Parser parser{ text };
		Value result;
		if (!parser.ParseValue(result)) return false;
		parser.SkipSpace();
		if (parser.pos != text.size()) return false;
		out = std::move(result);
		return true;
	}
}
