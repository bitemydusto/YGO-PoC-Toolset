#pragma once

#include <functional>
#include <string>
#include <vector>

namespace DebugMenu
{
	// A single menu screen. Lines are printed in the order they were added;
	// only items (Add) are selectable and numbered, info/header lines are display-only.
	class Menu
	{
	public:
		explicit Menu(std::string title);

		void Info(std::string text);
		void Header(std::string text);
		void Add(std::string label, std::function<void()> action);

		void Print(const std::string& exitLabel) const;
		size_t ItemCount() const;
		void Invoke(size_t index) const;

	private:
		struct Line
		{
			enum class Kind { Info, Header, Item };
			Kind kind;
			std::string text;
			std::function<void()> action;
		};

		std::string title_;
		std::vector<Line> lines_;
		size_t itemCount_ = 0;
	};

	// Shows a menu until the user picks the exit entry (0). The menu is rebuilt on
	// every iteration, so names, counts and states are always current.
	void Run(const std::string& title, const std::function<void(Menu&)>& build, const std::string& exitLabel = "Back");

	// Entry point of the "menu" command. Blocks until the user quits.
	void OpenMainMenu();
}