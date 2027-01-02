#pragma once

#include "client/gamemode/GameMode.h"

class CreativeMode : public GameMode
{
public:
	explicit CreativeMode(Minecraft &minecraft);

	bool canHurtPlayer() override;
	bool isCreativeMode() const override { return true; }
	float getPickRange() override;
	bool destroyBlock(int_t x, int_t y, int_t z, Facing face) override;
	void startDestroyBlock(int_t x, int_t y, int_t z, Facing face) override;
	void tick() override;
};
