#include "client/gui/CreativeSearchScreen.h"

#include <algorithm>

#include "client/Minecraft.h"
#include "client/gui/ContainerScreen.h"
#include "client/gui/GuiTextField.h"
#include "client/gui/SmallButton.h"
#include "client/gamemode/GameMode.h"
#include "client/locale/Language.h"
#include "world/entity/player/Player.h"
#include "world/item/Item.h"
#include "world/item/ItemInstance.h"
#include "world/level/tile/Tile.h"
#include "java/String.h"
#include "lwjgl/Keyboard.h"

namespace
{
	constexpr int_t ITEMS_PER_PAGE = 12;

	char_t foldAscii(char_t c)
	{
		return c >= u'A' && c <= u'Z' ? c + (u'a' - u'A') : c;
	}

	bool containsFolded(const jstring &text, const jstring &query)
	{
		if (query.empty())
			return true;
		for (size_t start = 0; start + query.size() <= text.size(); ++start)
		{
			size_t i = 0;
			for (; i < query.size(); ++i)
			{
				if (foldAscii(text[start + i]) != foldAscii(query[i]))
					break;
			}
			if (i == query.size())
				return true;
		}
		return false;
	}
}

CreativeSearchScreen::CreativeSearchScreen(Minecraft &minecraft, std::shared_ptr<Screen> lastScreen)
	: Screen(minecraft), lastScreen(lastScreen)
{
}

CreativeSearchScreen::~CreativeSearchScreen() = default;

void CreativeSearchScreen::init()
{
	Language &language = Language::getInstance();
	searchField = std::make_unique<GuiTextField>(*this, font, width / 2 - 100, height / 4, 200, 20, u"");
	searchField->isFocused = true;
	buttons.push_back(Util::make_shared<Button>(1, width / 2 - 100, height / 4 + 166, 64, 20, u"<"));
	buttons.push_back(Util::make_shared<Button>(2, width / 2 - 32, height / 4 + 166, 64, 20, u">"));
	buttons.push_back(Util::make_shared<Button>(3, width / 2 + 36, height / 4 + 166, 64, 20, language.getElement(u"gui.done")));
	updateResults();
}

void CreativeSearchScreen::tick()
{
	if (searchField != nullptr)
	{
		searchField->updateCursorCounter();
		updateResults();
	}
}

void CreativeSearchScreen::keyPressed(char_t eventCharacter, int_t eventKey)
{
	if (eventKey == lwjgl::Keyboard::KEY_ESCAPE || eventKey == lwjgl::Keyboard::KEY_E)
	{
		minecraft.setScreen(lastScreen);
		return;
	}
	if (searchField != nullptr)
		searchField->textboxKeyTyped(eventCharacter, eventKey);
}

void CreativeSearchScreen::mouseClicked(int_t x, int_t y, int_t buttonNum)
{
	Screen::mouseClicked(x, y, buttonNum);
	if (searchField != nullptr)
		searchField->mouseClicked(x, y, buttonNum);
	if (buttonNum != 0)
		return;

	int_t left = width / 2 - 108;
	int_t top = height / 4 + 32;
	int_t col = (x - left) / 108;
	int_t row = (y - top) / 20;
	if (x < left || col < 0 || col > 1 || row < 0 || row >= 6)
		return;
	size_t index = static_cast<size_t>(page * ITEMS_PER_PAGE + row * 2 + col);
	if (index < matchingItems.size())
		addItem(matchingItems[index]);
}

void CreativeSearchScreen::mouseScrolled(int_t x, int_t y, int_t scrollAmount)
{
	(void)x;
	(void)y;
	if (scrollAmount == 0)
		return;
	int_t pageCount = std::max<int_t>(1, (static_cast<int_t>(matchingItems.size()) + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE);
	page = std::max<int_t>(0, std::min(pageCount - 1, page + (scrollAmount > 0 ? -1 : 1)));
}

void CreativeSearchScreen::buttonClicked(Button &button)
{
	int_t pageCount = std::max<int_t>(1, (static_cast<int_t>(matchingItems.size()) + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE);
	if (button.id == 1)
		page = std::max<int_t>(0, page - 1);
	else if (button.id == 2)
		page = std::min<int_t>(pageCount - 1, page + 1);
	else if (button.id == 3)
		minecraft.setScreen(lastScreen);
}

void CreativeSearchScreen::updateResults()
{
	matchingItems.clear();
	jstring query = searchField == nullptr ? jstring() : searchField->getText();
	int_t count = std::max(static_cast<int_t>(Item::items.size()), static_cast<int_t>(Tile::tiles.size()));
	for (int_t id = 1; id < count; ++id)
	{
		if ((id >= static_cast<int_t>(Item::items.size()) || Item::items[id] == nullptr)
			&& (id >= static_cast<int_t>(Tile::tiles.size()) || Tile::tiles[id] == nullptr))
			continue;
		jstring name = ContainerScreen::getTooltipName(ItemInstance(id, 1, 0));
		if (containsFolded(name, query))
			matchingItems.push_back(id);
	}
	int_t pageCount = std::max<int_t>(1, (static_cast<int_t>(matchingItems.size()) + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE);
	page = std::max<int_t>(0, std::min(pageCount - 1, page));
}

void CreativeSearchScreen::addItem(int_t itemId)
{
	if (minecraft.player == nullptr || minecraft.gameMode == nullptr || !minecraft.gameMode->isCreativeMode())
		return;
	ItemInstance stack(itemId, 64, 0);
	minecraft.player->inventory.add(stack);
}

void CreativeSearchScreen::render(int_t xm, int_t ym, float a)
{
	renderBackground();
	drawCenteredString(font, u"Search Items", width / 2, height / 4 - 20, 0xFFFFFF);
	if (searchField != nullptr)
		searchField->drawTextBox();

	int_t left = width / 2 - 108;
	int_t top = height / 4 + 32;
	for (int_t row = 0; row < 6; ++row)
	{
		for (int_t col = 0; col < 2; ++col)
		{
			size_t index = static_cast<size_t>(page * ITEMS_PER_PAGE + row * 2 + col);
			int_t x = left + col * 108;
			int_t y = top + row * 20;
			fill(x, y, x + 104, y + 18, 0xFF404040);
			fill(x + 1, y + 1, x + 103, y + 17, 0xFF101010);
			if (index < matchingItems.size())
			{
				jstring label = ContainerScreen::getTooltipName(ItemInstance(matchingItems[index], 1, 0));
				if (font.width(label) > 96)
					label = label.substr(0, 15) + u"...";
				drawString(font, label, x + 4, y + 5, 0xFFFFFF);
			}
		}
	}
	int_t pageCount = std::max<int_t>(1, (static_cast<int_t>(matchingItems.size()) + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE);
	drawCenteredString(font, String::toString(page + 1) + u" / " + String::toString(pageCount),
		width / 2, height / 4 + 156, 0xA0A0A0);
	Screen::render(xm, ym, a);
}
