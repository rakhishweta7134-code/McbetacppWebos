#pragma once

#include "client/gui/Screen.h"

class GuiTextField;

class CreativeSearchScreen : public Screen
{
private:
	std::shared_ptr<Screen> lastScreen;
	std::unique_ptr<GuiTextField> searchField;
	std::vector<int_t> matchingItems;
	int_t page = 0;

	void updateResults();
	void addItem(int_t itemId);

public:
	CreativeSearchScreen(Minecraft &minecraft, std::shared_ptr<Screen> lastScreen);
	~CreativeSearchScreen() override;

	bool wantsTextInput() const override { return true; }
	bool textInputAutoOpen() const override { return true; }
	bool isPauseScreen() override { return false; }
	void init() override;
	void tick() override;

protected:
	void keyPressed(char_t eventCharacter, int_t eventKey) override;
	void mouseClicked(int_t x, int_t y, int_t buttonNum) override;
	void mouseScrolled(int_t x, int_t y, int_t scrollAmount) override;
	void buttonClicked(Button &button) override;

public:
	void render(int_t xm, int_t ym, float a) override;
};
