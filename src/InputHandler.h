//
// Created by patrik on 5/13/25.
//

#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H
#include <map>
#include <memory>

#include "SFML/Window/Keyboard.hpp"

#include <SFML/Window/Event.hpp>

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

  std::map<int, Key> m_keyboardBinds;
  Key& getKey(int code);
  bool isBound(int k);

  public:
  static InputHandler* Instance();

  bool keyDown(int code);

  bool keyUp(int code);

  bool keyPress(int code);

  bool keyRelease(int code);

  void update();

  void updateReleases(sf::Event e);

  void bindKey(int code, sf::Keyboard::Key key);

};



#endif //INPUTHANDLER_H
