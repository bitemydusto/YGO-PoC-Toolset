#pragma once

// Small JSON value with a parser and writer, enough for the lobby protocol.

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace Browser::Json
{
	class Value
	{
	public:
		enum class Type { Null, Bool, Number, String, Array, Object };

		Value() = default;
		Value(std::nullptr_t) {}
		Value(bool value) : type(Type::Bool), boolean(value) {}
		Value(int value) : type(Type::Number), number(value) {}
		Value(unsigned int value) : type(Type::Number), number(value) {}
		Value(long value) : type(Type::Number), number(value) {}
		Value(unsigned long value) : type(Type::Number), number(value) {}
		Value(long long value) : type(Type::Number), number((double)value) {}
		Value(double value) : type(Type::Number), number(value) {}
		Value(const char* value) : type(Type::String), string(value) {}
		Value(std::string value) : type(Type::String), string(std::move(value)) {}

		static Value MakeArray() { Value v; v.type = Type::Array; return v; }
		static Value MakeObject() { Value v; v.type = Type::Object; return v; }

		Type GetType() const { return type; }
		bool IsNull() const { return type == Type::Null; }
		bool IsObject() const { return type == Type::Object; }
		bool IsArray() const { return type == Type::Array; }

		// Typed reads with a fallback when the value has another type
		bool AsBool(bool fallback = false) const { return type == Type::Bool ? boolean : fallback; }
		double AsNumber(double fallback = 0) const { return type == Type::Number ? number : fallback; }
		int64_t AsInt(int64_t fallback = 0) const { return type == Type::Number ? (int64_t)number : fallback; }
		const std::string& AsString() const;

		// Object access: returns a null value when the key is missing
		const Value& operator[](const std::string& key) const;
		Value& Set(const std::string& key, Value value);
		const std::map<std::string, Value>& Members() const { return object; }

		// Array access
		const std::vector<Value>& Items() const { return array; }
		void Push(Value value) { array.push_back(std::move(value)); }

		std::string Dump() const;

	private:
		void DumpTo(std::string& out) const;

		Type type = Type::Null;
		bool boolean = false;
		double number = 0;
		std::string string;
		std::vector<Value> array;
		std::map<std::string, Value> object;
	};

	// Returns false (and leaves out unchanged) when the text is not valid JSON
	bool Parse(const std::string& text, Value& out);
}
