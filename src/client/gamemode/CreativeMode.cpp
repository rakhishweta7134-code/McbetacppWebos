#include "client/gamemode/CreativeMode.h"

#include "client/Minecraft.h"
#include "client/player/LocalPlayer.h"

CreativeMode::CreativeMode(Minecraft &minecraft) : GameMode(minecraft)
{
	instaBuild = true;
}

bool CreativeMode::canHurtPlayer()
{
	return false;
}

float CreativeMode::getPickRange()
{
	return 5.0f;
}

bool CreativeMode::destroyBlock(int_t x, int_t y, int_t z, Facing face)
{
	return GameMode::destroyBlock(x, y, z, face);
}

void CreativeMode::startDestroyBlock(int_t x, int_t y, int_t z, Facing face)
{
	destroyBlock(x, y, z, face);
}

void CreativeMode::tick()
{
	if (minecraft.player != nullptr)
		minecraft.player->health = Player::MAX_HEALTH;
}
