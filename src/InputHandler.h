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

class InputHandler {
  private:
    static std::unique_ptr<InputHandler> ms_Instance;
    InputHandler();

    struct Key{
      int curState;
      int prevState;

      sf::Keyboard::Key key;
      Key(sf::Keyboard::Key k)
      {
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
  std::map<int, Key> m_keyboardBinds;

  Key& getKey(int code);
  Mouse& getMouse(int code);

  bool isBound(int k);
  bool isMouseBound(int k);
  public:
  static InputHandler* Instance();
  // Keyboard
  bool keyDown(int code);

  bool keyUp(int code);

  bool keyPress(int code);

  bool keyRelease(int code);

  void bindKey(int code, sf::Keyboard::Key key);

  // Mouse
  void bindMouse(int code, sf::Mouse::Button button);
  bool mouseDown(int code);
  bool mouseUp(int code);
  bool mousePress(int code);
  bool mouseRelease(int code);
  sf::Vector2i getMousePosition();

  // Update
  void update();
  void updateReleases(sf::Event e);

};



#endif //INPUTHANDLER_H
