//
// Created by patrik on 5/13/25.
//

#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

#include <map>
#include <memory>

#include "SFML/Window/Keyboard.hpp"
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Mouse.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window.hpp>
#include "SFML/Graphics/RenderWindow.hpp"

class InputHandler {
private:
    static std::unique_ptr<InputHandler> ms_Instance;

    InputHandler();

    struct Key {
        int curState;
        int prevState;

        sf::Keyboard::Key key;

        Key(sf::Keyboard::Key k) {
            this->curState = 0;
            this->prevState = 0;
            this->key = k;
        }
    };

    struct Mouse {
        int curState;
        int prevState;
        sf::Mouse::Button button;

        Mouse(sf::Mouse::Button b)
                : curState(0), prevState(0), button(b) {}

        //Mouse() : curState(0), prevState(0), button(sf::Mouse::Button::Left) {}
    };

    std::map<int, Mouse> m_mouseBinds;
    std::vector<Key> m_keyboardBinds;
    float scrollDelta = 0.f;
///
/// @param code mapping to a key
/// @return the Key struct of the mapp
    Key &getKey(int code);

    Mouse &getMouse(int code);

///
/// @param k mapping to a key
/// @return true if the mapping to a key is used
    bool isBound(int k) const;
///
/// @param k mapping to a button
/// @return true if the mapping to a MouseButton is used
    bool isMouseBound(int k);

public:
///
/// @return the actual instance adress
    static InputHandler *Instance();

// Keyboard

///
/// @param code mapping to the key
/// @return true if key is held down
    bool keyDown(int code);

///
/// @param code mapping to the key
/// @return true if key is up
    bool keyUp(int code);

///
/// @param code mapping to the key
/// @return true if key is pressed
    bool keyPress(int code);

///
/// @param code mapping to the key
/// @return true if key is released
    bool keyRelease(int code);

///
/// @param code new mapping to the key
/// @param key the actual key
    void bindKey(sf::Keyboard::Key key);

    void bindKey(int keyCode);

// Mouse
///
/// @param code new mapping to the key
/// @param key the actual key
    void bindMouse(int code, sf::Mouse::Button button);
///
/// @param code mapping to the key
/// @return true if mouse button is held down
    bool mouseDown(int code);
///
/// @param code mapping to the key
/// @return true if mouse button is up
    bool mouseUp(int code);
///
/// @param code mapping to the key
/// @return true if mouse button is pressed
    bool mousePress(int code);
///
/// @param code mapping to the key
/// @return true if mouse button is released
    bool mouseRelease(int code);
///
/// @return mouse position
    sf::Vector2i getMousePosition();
    static sf::Vector2i getMousePosition(const sf::RenderWindow &window);

// Update
///
///updates inputs, place at the end of the gameloop to make key reusable
    void update();

/// updates the releases and presses of key's and MouseButtons
/// @param e the sfml event
    void updateReleases(sf::Event e);
///
/// @returns the current scroll delta as float
    float getScrollDelta() const;


/// resets the scroll delta
///
    void resetScroll(); // Zum Zurücksetzen nach Verarbeitung

};


#endif //INPUTHANDLER_H
