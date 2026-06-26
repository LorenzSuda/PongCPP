#pragma once

#include "core/InputAction.hpp"
#include "utility/FVector2.h"
#include <array>

class InputManager
{
    private:
         static constexpr size_t ACTION_COUNT = static_cast<size_t>(Action::COUNT); //se non fai il cast a compile time non funziona,
                                                                                  //perché Action è un enum class e non un enum class con valori interi espliciti,
                                                                                  //quindi non è possibile dedurre il numero di elementi senza il cast:
                                                                                  //quindi senza size_t(ACTION::COUNT) non compila!!!
        std::array<int, ACTION_COUNT> keyBindings; 
        std::array<bool, ACTION_COUNT> keyDowns; //se hai premuto
        std::array<bool, ACTION_COUNT> keyUps; //se hai lasciato
        std::array<bool, ACTION_COUNT> keyStates; //true finché è premuto

        // std::array<bool, 3> mouseButtonDowns; //se hai premuto
        // std::array<bool, 3> mouseButtonUps; //se hai lasciato
        // std::array<bool, 3> mouseButtonStates; //se è premuto (true finché è premuto, false altrimenti)

        FVector2 mousePos;
        FVector2 mouseDelta;
        float mouseWheel;

        size_t ToIndex(Action action) const
        {
            return static_cast<size_t>(action); //RICORDATE che Action è un enum class ecco perché le "etichette" le becchi subito con action e basta!
                                                //di solito gli enum li vedi nelle classi normali e bla bla..
        }

    public:

        InputManager();

        void BindKey(Action action, const int key);
        void UnbindKey(Action action); // permette di rimuovere un binding, ad esempio se vogliamo disabilitare un'azione o assegnarla a un altro tasto
        void Update();

        bool GetActionDown(Action action) const; // TRUE: alla pressione
        bool GetActionUp(Action action) const; // TRUE: rilascio
        bool GetActionState(Action action) const; // TRUE: finche è premuto

        FVector2 GetMousePos() const;
        FVector2 GetMouseDelta() const;
        float GetMouseWheel() const;

        bool GetMouseButtonDown(int button) const;
        bool GetMouseButtonUp(int button) const;
        bool GetMouseButtonState(int button) const;


};