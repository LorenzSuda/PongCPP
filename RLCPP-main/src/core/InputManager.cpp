#include "core/InputManager.h"

InputManager::InputManager()
{
    for (auto& keyBinding : keyBindings)
    {
        keyBinding = -1; // -1 perché tutte le combinazioni di tasti sono positive: Key_W = 87, Key_Space = 32 etc etc...etchiù!!!
    }

    keyDowns.fill(false);
    keyUps.fill(false);
    keyStates.fill(false);

    mousePos = {0, 0};
    mouseDelta = {0, 0};
    mouseWheel = 0.0f;
}

void InputManager::BindKey(Action action, const int key)
{
    keyBindings[ToIndex(action)] = key;
}

void InputManager::UnbindKey(Action action)
{
    keyBindings[ToIndex(action)] = -1;   //-1 significa: non è un keycode valido, quindi quale sarà il valore se devi scollegarlo???? Non fa il drogato!  
    keyDowns[ToIndex(action)] = false;   
    keyUps[ToIndex(action)] = false;   
    keyStates[ToIndex(action)] = false; 
}

void InputManager::Update()
{
    keyDowns.fill(false);
    keyUps.fill(false); 

    for (int i = 0; i < keyBindings.size(); ++i)
    {
        const int Key = keyBindings[i];
        if (Key == -1) continue;

        bool currentlyKeyDown = IsKeyDown(Key);

        //supponendo che inizi a premere il tasto IN QUESTO FRAME perche prima IL FRAME era keyDowns.fill(false):
        keyDowns[i] = currentlyKeyDown && !keyStates[i]; //appena premuto in questo frame (keyDowns): se è premuto e non era premuto prima, allora è un nuovo "down"
        keyUps[i] = !currentlyKeyDown && keyStates[i];  //appena rilasciato in questo frame (keyUps): se non è premuto e prima era premuto, allora è un nuovo "up"
        keyStates[i] = currentlyKeyDown;                //                premuto adesso (keyStates): se è premuto, allora IsKeyDown è true!
    }

    const FVector2 oldMousePos = mousePos; 
    mousePos = GetMousePosition();
    mouseDelta = mousePos - oldMousePos;
    mouseWheel = GetMouseWheel();
}

bool InputManager::GetActionDown(Action action) const
{
    return keyDowns[ToIndex(action)];
}

bool InputManager::GetActionUp(Action action) const
{
    return keyUps[ToIndex(action)];
}

bool InputManager::GetActionState(Action action) const
{
    return keyStates[ToIndex(action)];
}

FVector2 InputManager::GetMousePos() const
{
    return mousePos;
}

FVector2 InputManager::GetMouseDelta() const
{
    return mouseDelta;
}

float InputManager::GetMouseWheel() const
{
    return mouseWheel;
}

bool InputManager::GetMouseButtonDown(int button) const
{
    return IsMouseButtonDown(button);
}

bool InputManager::GetMouseButtonUp(int button) const
{
    return IsMouseButtonReleased(button);
}

bool InputManager::GetMouseButtonState(int button) const
{
    return IsMouseButtonPressed(button);
}