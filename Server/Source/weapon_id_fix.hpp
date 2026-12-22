#pragma once

#include <player.hpp>
#include <utils.hpp>
#include <values.hpp>

// Keep custom IDs separate from built-in damage reasons.
constexpr int FIRST_CUSTOM_WEAPON_ID = 100;

// Use the Desert Eagle slot for damage validation only.
constexpr uint8_t CUSTOM_WEAPON_FALLBACK_ID = 24;

inline bool isCustomWeaponId(int weapon)
{
	return weapon >= FIRST_CUSTOM_WEAPON_ID && weapon <= 255;
}

inline int8_t getWeaponSlotFixed(int weapon)
{
	if (weapon >= 0 && weapon <= 255)
	{
		int8_t slot = WeaponSlotData(uint8_t(weapon)).slot();
		if (slot != INVALID_WEAPON_SLOT)
		{
			return slot;
		}
	}

	if (isCustomWeaponId(weapon))
	{
		return WeaponSlotData(CUSTOM_WEAPON_FALLBACK_ID).slot();
	}

	return INVALID_WEAPON_SLOT;
}

inline bool isWeaponShootableFixed(int weapon)
{
	if (weapon >= 0 && weapon <= 255 && WeaponSlotData(uint8_t(weapon)).shootable())
	{
		return true;
	}

	return isCustomWeaponId(weapon);
}

inline bool isWeaponForTakenDamageValidFixed(int weapon)
{
	if (weapon < 0 || weapon > 255)
	{
		return false;
	}

	if (IsWeaponForTakenDamageValid(weapon))
	{
		return true;
	}

	return isCustomWeaponId(weapon);
}
