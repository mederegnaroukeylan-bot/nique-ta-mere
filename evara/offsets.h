#pragma once
#include <cstdint>

namespace Offsets
{
    // ===== BUILD 2699 =====
    namespace Build2699 {
        namespace World { static constexpr uintptr_t Offset = 0x25667E8; };
        namespace ReplayInterface { static constexpr uintptr_t Offset = 0x1F2E7A8; };
        namespace Viewport { static constexpr uintptr_t Offset = 0x1FD6F70; };
        namespace Camera { static constexpr uintptr_t Offset = 0x1FD7E18; };
        namespace WorldOffsets {
            static constexpr uintptr_t IsPlayerAiming = 0x2C32630;
            static constexpr uintptr_t PlayerAimingAt = 0x1FE5360;
            static constexpr uintptr_t HandleBullet = 0xFF1B40;
            static constexpr uintptr_t BlipList = 0x1F4F940;
            static constexpr uintptr_t CanCombatRoll = 0x6F7EDC;
        };
        namespace Player {
            static constexpr uintptr_t EntityType = 0x10B8;
            static constexpr uintptr_t Armor = 0x1530;
            static constexpr uintptr_t BoneBase = 0x430;
            static constexpr uintptr_t PlayerInfo = 0x10A8;
            static constexpr uintptr_t NetID = 0x88;
            static constexpr uintptr_t WeaponManager = 0x10D8;
            static constexpr uintptr_t FragInsNmGTA = 0x1450;
            static constexpr uintptr_t ConfigFlags = 0x1464;
            static constexpr uintptr_t MaxHealth = 0x2A0;
            static constexpr uintptr_t Stamina = 0xCF4;
            static constexpr uintptr_t VisibleFlag = 0x145C;
            static constexpr uintptr_t Health = 0x280;
            static constexpr uintptr_t Alpha = 0x29C;
        };
        namespace Vehicle {
            static constexpr uintptr_t VehiclePtr = 0x0D30;
            static constexpr uintptr_t LastVehicle = 0xD30;
            static constexpr uintptr_t Handling = 0x938;
            static constexpr uintptr_t EngineHealth = 0x908;
            static constexpr uintptr_t BodyHealth = 0x840;
            static constexpr uintptr_t Driver = 0xC68;
            static constexpr uintptr_t DoorLock = 0x1390;
        };
    };

    // ===== BUILD 2944 =====
    namespace Build2944 {
        namespace World { static constexpr uintptr_t Offset = 0x257BEA0; };
        namespace ReplayInterface { static constexpr uintptr_t Offset = 0x1F42068; };
        namespace Viewport { static constexpr uintptr_t Offset = 0x1FEAAC0; };
        namespace Camera { static constexpr uintptr_t Offset = 0x1FEB968; };
        namespace WorldOffsets {
            static constexpr uintptr_t IsPlayerAiming = 0x2CE2A94;
            static constexpr uintptr_t PlayerAimingAt = 0x1FF8AF0;
            static constexpr uintptr_t HandleBullet = 0x1003F80;
            static constexpr uintptr_t BlipList = 0x1FF3130;
            static constexpr uintptr_t CanCombatRoll = 0x7014E0;
        };
        namespace Player {
            static constexpr uintptr_t EntityType = 0x1098;
            static constexpr uintptr_t Armor = 0x150C;
            static constexpr uintptr_t BoneBase = 0x430;
            static constexpr uintptr_t PlayerInfo = 0x10A8;
            static constexpr uintptr_t NetID = 0xE8;
            static constexpr uintptr_t WeaponManager = 0x10B8;
            static constexpr uintptr_t FragInsNmGTA = 0x1430;
            static constexpr uintptr_t ConfigFlags = 0x1444;
            static constexpr uintptr_t MaxHealth = 0x284;
            static constexpr uintptr_t Stamina = 0xCF4;
            static constexpr uintptr_t VisibleFlag = 0x145C;
            static constexpr uintptr_t Health = 0x280;
        };
        namespace Vehicle {
            static constexpr uintptr_t VehiclePtr = 0x0D10;
            static constexpr uintptr_t LastVehicle = 0xD10;
            static constexpr uintptr_t Handling = 0x918;
            static constexpr uintptr_t EngineHealth = 0x8E8;
            static constexpr uintptr_t BodyHealth = 0x820;
            static constexpr uintptr_t Driver = 0xC48;
            static constexpr uintptr_t DoorLock = 0x1370;
        };
    };

    // ===== BUILD 3095 =====
    namespace Build3095 {
        namespace World { static constexpr uintptr_t Offset = 0x2593320; };
        namespace ReplayInterface { static constexpr uintptr_t Offset = 0x1F58B58; };
        namespace Viewport { static constexpr uintptr_t Offset = 0x20019E0; };
        namespace Camera { static constexpr uintptr_t Offset = 0x2002888; };
        namespace WorldOffsets {
            static constexpr uintptr_t IsPlayerAiming = 0x2D3839C;
            static constexpr uintptr_t PlayerAimingAt = 0x200FA10;
            static constexpr uintptr_t HandleBullet = 0x100F5A4;
            static constexpr uintptr_t BlipList = 0x2002FA0;
            static constexpr uintptr_t CanCombatRoll = 0x7072C0;
        };
        namespace Player {
            static constexpr uintptr_t EntityType = 0x1098;
            static constexpr uintptr_t Armor = 0x150C;
            static constexpr uintptr_t BoneBase = 0x430;
            static constexpr uintptr_t PlayerInfo = 0x10A8;
            static constexpr uintptr_t NetID = 0xE8;
            static constexpr uintptr_t WeaponManager = 0x10B8;
            static constexpr uintptr_t FragInsNmGTA = 0x1430;
            static constexpr uintptr_t ConfigFlags = 0x1444;
            static constexpr uintptr_t MaxHealth = 0x284;
            static constexpr uintptr_t Stamina = 0xCF4;
            static constexpr uintptr_t VisibleFlag = 0x145C;
            static constexpr uintptr_t Health = 0x280;
        };
        namespace Vehicle {
            static constexpr uintptr_t VehiclePtr = 0x0D30;
            static constexpr uintptr_t LastVehicle = 0xD10;
            static constexpr uintptr_t Handling = 0x938;
            static constexpr uintptr_t EngineHealth = 0x908;
            static constexpr uintptr_t BodyHealth = 0x820;
            static constexpr uintptr_t Driver = 0xC90;
            static constexpr uintptr_t DoorLock = 0x13C0;
        };
    };

    // ===== BUILD 3258 =====
    namespace Build3258 {
        namespace World { static constexpr uintptr_t Offset = 0x25B14B0; };
        namespace ReplayInterface { static constexpr uintptr_t Offset = 0x1FBD4F0; };
        namespace Viewport { static constexpr uintptr_t Offset = 0x201DBA0; };
        namespace Camera { static constexpr uintptr_t Offset = 0x201E7D0; };
        namespace WorldOffsets {
            static constexpr uintptr_t IsPlayerAiming = 0x2D3839C;
            static constexpr uintptr_t PlayerAimingAt = 0x200FA10;
            static constexpr uintptr_t HandleBullet = 0x101A5F4;
            static constexpr uintptr_t BlipList = 0x2002FA0;
            static constexpr uintptr_t CanCombatRoll = 0x7072C0;
        };
        namespace Player {
            static constexpr uintptr_t EntityType = 0x1098;
            static constexpr uintptr_t Armor = 0x150C;
            static constexpr uintptr_t BoneBase = 0x430;
            static constexpr uintptr_t PlayerInfo = 0x10A8;
            static constexpr uintptr_t NetID = 0xE8;
            static constexpr uintptr_t WeaponManager = 0x10B8;
            static constexpr uintptr_t FragInsNmGTA = 0x1430;
            static constexpr uintptr_t ConfigFlags = 0x1444;
            static constexpr uintptr_t MaxHealth = 0x284;
            static constexpr uintptr_t Stamina = 0xCF4;
            static constexpr uintptr_t VisibleFlag = 0x145C;
            static constexpr uintptr_t Health = 0x280;
            static constexpr uintptr_t Alpha = 0x29C; // Transparence
        };
        namespace Vehicle {
            static constexpr uintptr_t VehiclePtr = 0x0D30;
            static constexpr uintptr_t LastVehicle = 0xD10;
            static constexpr uintptr_t Handling = 0x938;
            static constexpr uintptr_t EngineHealth = 0x908;
            static constexpr uintptr_t BodyHealth = 0x820;
            static constexpr uintptr_t Driver = 0xC90;
            static constexpr uintptr_t DoorLock = 0x13C0;
        };
    };

    // ===== ENTITY OFFSETS (communs) =====
    namespace Entity {
        static constexpr uintptr_t LocalPlayer = 0x08;
        static constexpr uintptr_t CoordX = 0x90;
        static constexpr uintptr_t CoordY = 0x94;
        static constexpr uintptr_t CoordZ = 0x98;
    };
}