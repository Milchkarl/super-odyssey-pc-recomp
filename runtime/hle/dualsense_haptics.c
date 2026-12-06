#ifdef _WIN32
#include "dualsense_haptics.h"

#include <stdarg.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

#include "../rt.h"
#include "../../third_party/renhdrum/renhdrum_recomp_bridge.h"

// Chamadas serializadas pelo pad_rumble_lock. O bridge replica as amostras para todos os controles
// registrados, então só registramos o controle do Mario.
static _Atomic(SDL_Gamepad *) active_pad;

void hos_log(const char *fmt, ...) {
    char message[512];
    va_list args;
    va_start(args, fmt);
    vsnprintf(message, sizeof message, fmt, args);
    va_end(args);
    LOG("[haptics] %s\n", message);
}

int64_t hos_now_ns(void) {
    return (int64_t)SDL_GetTicksNS();
}

int hos_sdl_init(uint32_t subsystems) {
    return SDL_WasInit(subsystems) == subsystems;
}

void dualsense_haptics_set_pad(SDL_Gamepad *pad) {
    SDL_Gamepad *previous = atomic_exchange(&active_pad, NULL);
    if (previous) rh_detach(previous);
    if (!pad || SDL_GetGamepadVendor(pad) != 0x054c ||
        SDL_GetGamepadSteamHandle(pad) || SDL_IsJoystickVirtual(SDL_GetGamepadID(pad))) return;
    Uint16 product = SDL_GetGamepadProduct(pad);
    if (product != 0x0ce6 && product != 0x0df2) return;
    const char *enabled = getenv("ODYSSEY_RENHDRUM");
    if (enabled && !strcmp(enabled, "0")) return;

    rh_set_switch_gen(1);
    if (!rh_load()) return;
    // O SDL exige que o subsistema seja iniciado na thread principal, antes das tentativas do worker.
    if (SDL_GetGamepadConnectionState(pad) != SDL_JOYSTICK_CONNECTION_WIRELESS &&
        !SDL_WasInit(SDL_INIT_AUDIO) && !SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        LOG("[haptics] SDL audio initialization failed: %s\n", SDL_GetError());
        return;
    }
    rh_attach(pad);
    atomic_store(&active_pad, pad);
}

bool dualsense_haptics_has_pad(void) {
    return atomic_load(&active_pad) != NULL;
}

bool dualsense_haptics_vibration(int side, const float value[4]) {
    return dualsense_haptics_has_pad() && rh_vibration(side, value[0], value[1], value[2], value[3]);
}

void dualsense_haptics_shutdown(void) {
    atomic_store(&active_pad, NULL);
    rh_shutdown();
}
#endif
