#include "Console.h"
#include "Patch.h"
#include "Fear.h"
#include "Callback.h"
#include "MultiPointer.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <filesystem>

#include <vector>
#include <thread>
#include <atomic>
#include <Windows.h>
#include <XInput.h>
#pragma comment(lib, "Xinput.lib")
using namespace Fear;
using namespace std;

BuiltInVariable("gamepad::leftTrigger", bool, gamepadLeftTrigger, 0);
BuiltInVariable("gamepad::rightTrigger", bool, gamepadRightTrigger, 0);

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

    void PollLoop()
    {
        while (running) {
            for (DWORD i = 0; i < 4; ++i) {
                XINPUT_STATE state;
                ZeroMemory(&state, sizeof(XINPUT_STATE));
                if (XInputGetState(i, &state) == ERROR_SUCCESS) {
                    // Call the handler with current buttons and gamepad
                    HandleDPadInput(i, state.Gamepad.wButtons, &state.Gamepad);
                    prevStates[0].buttons = state.Gamepad.wButtons;
                }
            }
            Sleep(16); // approx 60Hz
        }
    }

    void HandleDPadInput(DWORD controllerIndex, DWORD buttons, const XINPUT_GAMEPAD* gamepad)
    {
        // Example: Detect button press/release for D-Pad directions
        static DWORD prevButtons[4] = { 0 };
        DWORD& prev = prevButtons[controllerIndex];

        // DPad Up
        if ((buttons & XINPUT_GAMEPAD_DPAD_UP) && !(prev & XINPUT_GAMEPAD_DPAD_UP))
        {
            if (gamepadLeftTrigger && gamepadRightTrigger)
            {
                PressKey(0x39);
            }
            else if (gamepadLeftTrigger)
            {
                PressKey(0x31);
            }
            else if (gamepadRightTrigger)
            {
                PressKey(0x35);
            }
            else
            {
                PressKey(VK_UP);
            }
        }
        if (!(buttons & XINPUT_GAMEPAD_DPAD_UP) && (prev & XINPUT_GAMEPAD_DPAD_UP))
        {
            ReleaseKey(0x39);
            ReleaseKey(0x31);
            ReleaseKey(0x35);
            ReleaseKey(VK_UP);
        }

        // DPad Down
        if ((buttons & XINPUT_GAMEPAD_DPAD_DOWN) && !(prev & XINPUT_GAMEPAD_DPAD_DOWN))
        {
            if (gamepadLeftTrigger && gamepadRightTrigger)
            {
                PressKey(0x30);
            }
            else if (gamepadLeftTrigger)
            {
                PressKey(0x32);
            }
            else if (gamepadRightTrigger)
            {
                PressKey(0x36);
            }
            else
            {
                PressKey(VK_DOWN);
            }
        }
        if (!(buttons & XINPUT_GAMEPAD_DPAD_DOWN) && (prev & XINPUT_GAMEPAD_DPAD_DOWN))
        {
            ReleaseKey(0x30);
            ReleaseKey(0x32);
            ReleaseKey(0x36);
            ReleaseKey(VK_DOWN);
        }

        // DPad Left
        if ((buttons & XINPUT_GAMEPAD_DPAD_LEFT) && !(prev & XINPUT_GAMEPAD_DPAD_LEFT))
        {
            if (gamepadLeftTrigger && gamepadRightTrigger)
            {
                PressKey(VK_OEM_1);
            }
            else if (gamepadLeftTrigger)
            {
                PressKey(0x33);
            }
            else if (gamepadRightTrigger)
            {
                PressKey(0x37);
            }
            else
            {
                PressKey(VK_LEFT);
            }
        }
        if (!(buttons & XINPUT_GAMEPAD_DPAD_LEFT) && (prev & XINPUT_GAMEPAD_DPAD_LEFT))
        {
            ReleaseKey(VK_OEM_1);
            ReleaseKey(0x33);
            ReleaseKey(0x37);
            ReleaseKey(VK_LEFT);
        }

        // DPad Right
        if ((buttons & XINPUT_GAMEPAD_DPAD_RIGHT) && !(prev & XINPUT_GAMEPAD_DPAD_RIGHT))
        {
            if (gamepadLeftTrigger && gamepadRightTrigger)
            {
                PressKey(VK_OEM_7);
            }
            else if (gamepadLeftTrigger)
            {
                PressKey(0x34);
            }
            else if (gamepadRightTrigger)
            {
                PressKey(0x38);
            }
            else
            {
                PressKey(VK_RIGHT);
            }
        }
        if (!(buttons & XINPUT_GAMEPAD_DPAD_RIGHT) && (prev & XINPUT_GAMEPAD_DPAD_RIGHT))
        {
            ReleaseKey(VK_OEM_7);
            ReleaseKey(0x34);
            ReleaseKey(0x38);
            ReleaseKey(VK_RIGHT);
        }


        // Right Thumb Button
        if ((buttons & XINPUT_GAMEPAD_A) && !(prev & XINPUT_GAMEPAD_A))
        {
        }
        if (!(buttons & XINPUT_GAMEPAD_A) && (prev & XINPUT_GAMEPAD_A))
        {
            Console::eval("gamepad::handleAButton();");
        }

        // Trigger detection without threshold
        bool leftTriggerPressed = (gamepad->bLeftTrigger > 25);
        if (leftTriggerPressed && !(prev & (1 << 8)))
        {
            // Trigger pressed
            gamepadLeftTrigger = 1;
        }
        if (!leftTriggerPressed && (prev & (1 << 8)))
        {
            // Trigger released
            gamepadLeftTrigger = 0;
        }

        // Right Trigger
        bool rightTriggerPressed = (gamepad->bRightTrigger > 25);
        if (rightTriggerPressed && !(prev & (1 << 9)))
        {
            // Trigger pressed
            gamepadRightTrigger = 1;
        }
        if (!rightTriggerPressed && (prev & (1 << 9)))
        {
            // Trigger released
            gamepadRightTrigger = 0;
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

#include <iostream>
#include <mutex>
#include <algorithm>

// -----------------------------------------------------------------------------
// Configuration
// -----------------------------------------------------------------------------
//static const float SENSITIVITY = 2.0f;       // Pixels per unit of normalized stick input
BuiltInVariable("pref::XinputSensitivity", float, SENSITIVITY, 2.0);
static const short DEADZONE = 2000;          // Ignore input below this threshold
static const bool USE_NONLINEAR = true;      // Use cubic curve for finer control
static const int POLL_INTERVAL_MS = 16;      // ~60Hz polling rate

// -----------------------------------------------------------------------------
// Global State
// -----------------------------------------------------------------------------
static std::atomic<bool> g_running{ false };
static std::thread g_gamepadThread;
static std::mutex g_initMutex; // Prevents concurrent init calls

// -----------------------------------------------------------------------------
// Helper Functions
// -----------------------------------------------------------------------------

/**
 * Applies deadzone and optional non-linear scaling to raw XInput axis value.
 * Returns a normalized value between -1.0 and 1.0.
 */
static float processAxis(short value)
{
    // 1. Check if value is within the deadzone
    if (abs(value) < DEADZONE) {
        return 0.0f;
    }

    // 2. Determine the sign (-1 or 1)
    float sign = (value < 0) ? -1.0f : 1.0f;

    // 3. Get the absolute magnitude
    float magnitude = static_cast<float>(abs(value));

    // 4. Remove the deadzone from the magnitude
    //    If value is 32767 and deadzone is 3000, effective range is 32767 - 3000
    float maxMagnitude = 32767.0f;
    float effectiveRange = maxMagnitude - static_cast<float>(DEADZONE);

    // 5. Normalize to [0, 1]
    float normalized = (magnitude - static_cast<float>(DEADZONE)) / effectiveRange;

    // 6. Clamp to 1.0 (in case of precision errors)
    if (normalized > 1.0f) normalized = 1.0f;

    // 7. Re-apply the sign
    return sign * normalized;
}

/**
 * Moves the system cursor based on delta inputs.
 */
static void moveCursorLowLevel(float dx, float dy)
{
    if (dx == 0.0f && dy == 0.0f)
    {
        return;
    }

    // Apply sensitivity
    int moveX = static_cast<int>(dx * SENSITIVITY);
    int moveY = static_cast<int>(dy * SENSITIVITY);

    // If movement is too small (sub-pixel), skip it to reduce noise
    if (moveX == 0 && moveY == 0)
    {
        return;
    }

    INPUT input = { 0 };
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = MOUSEEVENTF_MOVE;
    input.mi.dx = moveX;
    input.mi.dy = moveY;

    // Send the input event
    SendInput(1, &input, sizeof(INPUT));
}

/**
 * Gamepad polling thread function.
 */
BuiltInVariable("pref::xinputRightStick", bool, pref_xinputRightStick, 0);
static void gamepadPollingLoop()
{
    XINPUT_STATE state;
    DWORD result;

    while (g_running)
    {
        // Poll for gamepad state (player index 0 = first controller)
        result = XInputGetState(0, &state);

        if (result == ERROR_SUCCESS)
        {
            float dx;
            float dy;
            if (!pref_xinputRightStick)
            {
                dx = processAxis(state.Gamepad.sThumbLX);

                // Invert Y because screen coordinates increase downwards, 
                // but gamepad Y increases upwards.
                dy = processAxis(state.Gamepad.sThumbLY) * -1.0f;
            }
            else
            {
                dx = processAxis(state.Gamepad.sThumbRX);
                dy = processAxis(state.Gamepad.sThumbRY) * -1.0f;
            }

            moveCursorLowLevel(dx, dy);
        }

        // Sleep to reduce CPU usage
        std::this_thread::sleep_for(std::chrono::milliseconds(POLL_INTERVAL_MS));
    }
}

// -----------------------------------------------------------------------------
// BuiltInFunction Implementations
// -----------------------------------------------------------------------------

BuiltInFunction("initXinputCursor", _initXinputCursor)
{
    std::lock_guard<std::mutex> lock(g_initMutex);

    // Prevent double initialization
    if (g_running) {
        // Optionally log or return an error code here
        return "true";
    }

    // Start the polling thread
    g_running = true;
    g_gamepadThread = std::thread(gamepadPollingLoop);

    // Detach is not ideal; we want to join on shutdown.
    // But if the game is closed, the thread will be killed anyway.
    return "true";
}

BuiltInFunction("stopXinputCursor", _stopXinputCursor)
{
    std::lock_guard<std::mutex> lock(g_initMutex);

    if (!g_running) {
        return "true";
    }

    // Signal the thread to stop
    g_running = false;

    // Wait for the thread to finish cleanly
    if (g_gamepadThread.joinable()) {
        g_gamepadThread.join();
    }
    return "true";
}