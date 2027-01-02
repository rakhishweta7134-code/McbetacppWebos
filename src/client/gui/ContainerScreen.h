#pragma once

#include "client/gui/Screen.h"

class ItemInstance;

class ContainerScreen : public Screen
{
protected:
	explicit ContainerScreen(Minecraft &minecraft);
	static bool shouldClose(bool alive, bool removed);

public:
	// Shared item name formatting for inventory tooltips and creative search.
	static jstring getTooltipName(const ItemInstance &stack);

	void tick() override;
};
