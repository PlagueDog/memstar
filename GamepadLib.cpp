#include "Console.h"
#include "Patch.h"
#include "Fear.h"
#include "Callback.h"
#include "MultiPointer.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

#include <vector>
#include <thread>
#include <atomic>
#include <Windows.h>
#include <XInput.h>
#pragma comment(lib, "Xinput.lib")

void SetNumLockState(bool turnOn) {
    // First, check current Num Lock state
    BYTE nLKeyState = GetKeyState(VK_NUMLOCK);
    bool isOn = (nLKeyState & 0x0001) != 0;

    if (isOn != turnOn) {
        // Simulate pressing Num Lock
        INPUT input2 = { 0 };
        input2.type = INPUT_KEYBOARD;
        input2.ki.wVk = VK_NUMLOCK;
        input2.ki.dwFlags = 0; // Key down
        SendInput(1, &input2, sizeof(INPUT));

        // Simulate releasing Num Lock
        input2.ki.dwFlags = KEYEVENTF_KEYUP;
        SendInput(1, &input2, sizeof(INPUT));
    }
}

void PressKey(WORD vk) {
    INPUT input = { 0 };
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vk; // Virtual key code
    input.ki.dwFlags = 0; // Key down
    SendInput(1, &input, sizeof(INPUT));
}

// Function to simulate key release
void ReleaseKey(WORD vk) {
    INPUT input = { 0 };
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vk; // Virtual key code
    input.ki.dwFlags = KEYEVENTF_KEYUP; // Key up
    SendInput(1, &input, sizeof(INPUT));
}

struct ControllerState {
    DWORD buttons;
};

std::vector<ControllerState> prevStates(4);

class ControllerPoller {
public:
    ControllerPoller() : running(false) {}

    void Start() {
        if (running) return;
        // Initialize previous states
        for (int i = 0; i < 4; ++i) {
            prevStates[i].buttons = 0;
        }
        running = true;
        pollThread = std::thread(&ControllerPoller::PollLoop, this);
        Console::echo("Controller polling thread started");
    }

    void Stop() {
        if (!running) return;
        running = false;
        if (pollThread.joinable()) {
            pollThread.join();
        }
        Console::echo("Controller polling thread stopped");
    }

    ~ControllerPoller() {
        Stop();
    }

private:
    std::thread pollThread;
    std::atomic<bool> running;

    void PollLoop() {
        while (running) {
            for (DWORD i = 0; i < 4; ++i) {
                XINPUT_STATE state;
                ZeroMemory(&state, sizeof(XINPUT_STATE));
                if (XInputGetState(0, &state) == ERROR_SUCCESS) {
                    // Call the handler with current buttons and gamepad
                    HandleDPadInput(i, state.Gamepad.wButtons, &state.Gamepad);
                    prevStates[0].buttons = state.Gamepad.wButtons;
                }
            }
            Sleep(16); // approx 60Hz
        }
    }


    void HandleDPadInput(DWORD controllerIndex, DWORD buttons, const XINPUT_GAMEPAD* gamepad) {
        // Example: Detect button press/release for D-Pad directions
        static DWORD prevButtons[4] = { 0 };
        DWORD& prev = prevButtons[controllerIndex];
        // DPad Up
        if ((buttons & XINPUT_GAMEPAD_DPAD_UP) && !(prev & XINPUT_GAMEPAD_DPAD_UP)) {
            // Key down
            PressKey(VK_UP);
        }
        if (!(buttons & XINPUT_GAMEPAD_DPAD_UP) && (prev & XINPUT_GAMEPAD_DPAD_UP)) {
            // Key up
            ReleaseKey(VK_UP);
        }

        // DPad Down
        if ((buttons & XINPUT_GAMEPAD_DPAD_DOWN) && !(prev & XINPUT_GAMEPAD_DPAD_DOWN)) {
            PressKey(VK_DOWN);
        }
        if (!(buttons & XINPUT_GAMEPAD_DPAD_DOWN) && (prev & XINPUT_GAMEPAD_DPAD_DOWN)) {
            ReleaseKey(VK_DOWN);
        }

        // DPad Left
        if ((buttons & XINPUT_GAMEPAD_DPAD_LEFT) && !(prev & XINPUT_GAMEPAD_DPAD_LEFT)) {
            PressKey(VK_LEFT);
        }
        if (!(buttons & XINPUT_GAMEPAD_DPAD_LEFT) && (prev & XINPUT_GAMEPAD_DPAD_LEFT)) {
            ReleaseKey(VK_LEFT);
        }

        // DPad Right
        if ((buttons & XINPUT_GAMEPAD_DPAD_RIGHT) && !(prev & XINPUT_GAMEPAD_DPAD_RIGHT)) {
            PressKey(VK_RIGHT);
        }
        if (!(buttons & XINPUT_GAMEPAD_DPAD_RIGHT) && (prev & XINPUT_GAMEPAD_DPAD_RIGHT)) {
            ReleaseKey(VK_RIGHT);
        }

        // Trigger detection without threshold
        bool leftTriggerPressed = (gamepad->bLeftTrigger > 0);
        if (leftTriggerPressed && !(prev & (1 << 8))) {
            // Trigger pressed
            PressKey(VK_OEM_4); // or your custom key
        }
        if (!leftTriggerPressed && (prev & (1 << 8))) {
            // Trigger released
            ReleaseKey(VK_OEM_4);
        }

        // Right Trigger
        bool rightTriggerPressed = (gamepad->bRightTrigger > 0);
        if (rightTriggerPressed && !(prev & (1 << 9))) {
            // Trigger pressed
            PressKey(VK_OEM_6); // or your custom key
        }
        if (!rightTriggerPressed && (prev & (1 << 9))) {
            // Trigger released
            ReleaseKey(VK_OEM_6);
        }

        // Store current trigger states in prev for next iteration
        prev = buttons | (leftTriggerPressed << 8) | (rightTriggerPressed << 9);
    }
};

ControllerPoller g_ControllerPoller;

BuiltInFunction("initExtendedXinput", _StartControllerPolling)
{
    g_ControllerPoller.Start();
    return "true";
}

BuiltInFunction("stopExtendedXinput", _StopControllerPolling)
{
    g_ControllerPoller.Stop();
    return "true";
}