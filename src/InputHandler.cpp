//
// Created by patrik on 5/13/25.
//

#include "InputHandler.h"

std::unique_ptr<InputHandler> InputHandler::ms_Instance = nullptr;

///
/// @return the actual instance adress
InputHandler *InputHandler::Instance()
{
    if (!ms_Instance)
    {
        ms_Instance = std::make_unique<InputHandler>(InputHandler());
    }

    return ms_Instance.get();
}

InputHandler::InputHandler()
{
    //init singleton
}

///
/// @param k mapping to a key
/// @return true if the mapping to a key is used
bool InputHandler::isBound(int k)
{
    if (InputHandler::m_keyboardBinds.find(k) != InputHandler::m_keyboardBinds.end())
    {
        return true;
    }

    return false;
}

///
/// @param code mapping to the key
/// @return true if key is held down
bool InputHandler::keyDown(int code)
{
    if (!isBound(code))
        return false;

    if (getKey(code).curState)
        return true;

    return false;
}

///
/// @param code mapping to the key
/// @return true if button is up
bool InputHandler::keyUp(int code)
{
    if (!isBound((code)))
        return false;

    if (!getKey(code).curState)
        return true;

    return false;
}

///
/// @param code mapping to the key
/// @return true if button is pressed
bool InputHandler::keyPress(int code)
{
    if (!isBound(code))
        return false;

    if (getKey(code).prevState == 0 && getKey(code).curState == 1)
        return true;

    return false;
}

///
/// @param code mapping to the key
/// @return true if key is released
bool InputHandler::keyRelease(int code)
{
    if (!isBound(code))
        return false;

    if (getKey(code).prevState == 1 && getKey(code).curState == 0)
        return true;

    return false;
}

///
/// @param code new mapping to the key
/// @param key the actual key
void InputHandler::bindKey(int code, sf::Keyboard::Key key)
{
    if (isBound(code))
        getKey(code).key = key;
    else
        InputHandler::m_keyboardBinds.insert(std::make_pair(code, key));
}

///
///updates inputs, place at the end of the gameloop to make key reusable
void InputHandler::update()
{
    for (auto key : InputHandler::m_keyboardBinds)
    {
        getKey(key.first).prevState = key.second.curState;
    }
}

/// updates the releases and presses of key's
/// @param e the sfml event
void InputHandler::updateReleases(sf::Event e)
{
    if (e.type == sf::Event::KeyReleased)
    {
        for (auto pair : InputHandler::m_keyboardBinds)
        {
            if (pair.second.key == e.key.code)
                getKey(pair.first).curState = 0;
        }
    }
    if (e.type == sf::Event::KeyPressed)
    {
        for (auto pair : InputHandler::m_keyboardBinds)
        {
            if (pair.second.key == e.key.code)
                getKey(pair.first).curState = 1;
        }
    }
}

///
/// @param code mapping to a key
/// @return the Key struct of the mapp
InputHandler::Key& InputHandler::getKey(int code)
{
    return InputHandler::m_keyboardBinds.find(code)->second;
}
