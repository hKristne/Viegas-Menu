#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <GoldHEN.h>
#include "../include/offsets.h"
#include "../include/natives.h"

bool menuOpen = false;
int currentOption = 0;
const int maxOptions = 5;

bool godMode = false;
bool neverWanted = false;
bool superJump = false;

#define INPUT_FRONTEND_DOWN   187
#define INPUT_FRONTEND_UP     188
#define INPUT_FRONTEND_LEFT   189
#define INPUT_FRONTEND_ACCEPT 201
#define INPUT_FRONTEND_CANCEL 202

typedef bool (*IsDlcPresent_t)(uint32_t dlcHash);
IsDlcPresent_t Original_IsDlcPresent = nullptr;

void UpdateCheats() {
    int playerPed = Invoke<int>(HASH_PLAYER_PED_ID);
    int playerId = Invoke<int>(HASH_PLAYER_ID);

    Invoke<void>(HASH_SET_ENTITY_INVINCIBLE, playerPed, godMode);

    if (neverWanted) {
        Invoke<void>(HASH_SET_PLAYER_WANTED_LEVEL, playerId, 0, false);
        Invoke<void>(HASH_SET_PLAYER_WANTED_LEVEL_NOW, playerId, false);
    }

    if (superJump) {
        Invoke<void>(HASH_SET_SUPER_JUMP_THIS_FRAME, playerId);
    }
}

void DrawViegasMenu() {
    float menuX = 0.15f;
    float menuY = 0.15f;
    float width = 0.22f;

    DrawRect(menuX, menuY, width, 0.08f, 45, 10, 80, 240);
    DrawText("VIEGAS MENU", menuX - 0.085f, menuY - 0.02f, 0.65f, 255, 255, 255, 255);
    DrawText("v1.0 - CUSA00419 (1.57)", menuX - 0.085f, menuY + 0.015f, 0.30f, 200, 180, 255, 255);

    const char* options[maxOptions] = {
        godMode ? "God Mode: [ON]" : "God Mode: [OFF]",
        neverWanted ? "Sem Policia: [ON]" : "Sem Policia: [OFF]",
        superJump ? "Super Pulo: [ON]" : "Super Pulo: [OFF]",
        "Liberar Todas as Armas",
        "Limpar Nivel de Procurado"
    };

    for (int i = 0; i < maxOptions; i++) {
        float itemY = menuY + 0.06f + (i * 0.038f);

        if (i == currentOption) {
            DrawRect(menuX, itemY, width, 0.038f, 255, 255, 255, 210);
            DrawText(options[i], menuX - 0.095f, itemY - 0.012f, 0.38f, 15, 15, 15, 255);
        } else {
            DrawRect(menuX, itemY, width, 0.038f, 15, 15, 20, 190);
            DrawText(options[i], menuX - 0.095f, itemY - 0.012f, 0.38f, 240, 240, 240, 255);
        }
    }
}

void HandleMenuControls() {
    if (IsButtonJustPressed(INPUT_FRONTEND_LEFT)) {
        menuOpen = !menuOpen;
    }

    if (!menuOpen) return;

    if (IsButtonJustPressed(INPUT_FRONTEND_DOWN)) {
        currentOption = (currentOption + 1) % maxOptions;
    }
    if (IsButtonJustPressed(INPUT_FRONTEND_UP)) {
        currentOption = (currentOption - 1 + maxOptions) % maxOptions;
    }
    if (IsButtonJustPressed(INPUT_FRONTEND_CANCEL)) {
        menuOpen = false;
    }

    if (IsButtonJustPressed(INPUT_FRONTEND_ACCEPT)) {
        int playerPed = Invoke<int>(HASH_PLAYER_PED_ID);
        int playerId = Invoke<int>(HASH_PLAYER_ID);

        switch (currentOption) {
            case 0: godMode = !godMode; break;
            case 1: neverWanted = !neverWanted; break;
            case 2: superJump = !superJump; break;
            case 3: {
                uint32_t weapons[] = { 0x1B06D571, 0xBFEFFF6D, 0x05FC3C11, 0xB1CA77B1, 0x42BF8A85 };
                for (uint32_t w : weapons) {
                    Invoke<void>(HASH_GIVE_WEAPON_TO_PED, playerPed, w, 9999, false, true);
                }
                break;
            }
            case 4: {
                Invoke<void>(HASH_SET_PLAYER_WANTED_LEVEL, playerId, 0, false);
                Invoke<void>(HASH_SET_PLAYER_WANTED_LEVEL_NOW, playerId, false);
                break;
            }
        }
    }
}

bool Hook_IsDlcPresent(uint32_t dlcHash) {
    if (dlcHash == 0x96F02EE6) {
        UpdateCheats();
        HandleMenuControls();
        if (menuOpen) {
            DrawViegasMenu();
        }
    }
    return Original_IsDlcPresent(dlcHash);
}

extern "C" {
    int module_start(size_t argc, const void* args) {
        struct proc_info info;
        if (sys_sdk_proc_info(&info) == 0) {
            if (strcmp(info.titleid, "CUSA00419") != 0) {
                return 0;
            }
        }

        DetourFunction(GetAbsoluteAddress(OFFSET_IS_DLC_PRESENT), (void*)Hook_IsDlcPresent, (void**)&Original_IsDlcPresent);
        sys_sdk_notification_request("Viegas Menu carregado! Pressione Seta Esquerda.");
        return 0;
    }

    int module_stop(size_t argc, const void* args) {
        return 0;
    }
}
