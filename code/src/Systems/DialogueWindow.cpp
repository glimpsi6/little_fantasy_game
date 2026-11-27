#include "Systems/DialogueWindow.h"

/*
формат json
{
    0: {
        "name": "king",
        "background": "talk_king.png",
        "text": "hello..."
    },
    1: {
        "name": "hero",
        "background": "idle_nps.png",
        "text": "iam ok"
    },

    "flag": 0,
    "default": {
        "name": "king",
        "background": "talk_king.png",
        "text": "go... get out..."
    }
}

*/


DialogueWindow::DialogueWindow(std::string npcName, bool& dialogueStatus, ResourceManager& resMng, InputManager& inputMng) :
    UIElement(resMng), _inputMng(inputMng), _dialogueStatus(dialogueStatus), _frameId(0)
{
    //загрузка json dialogue для npcName
    //установка спрайта textWindow из глобальных ресурсов
    //в _maxFrameId записываем номер последнего кадра
    
    //если flag установлен в 1, то надо распечатать только default, а _maxFrameId = 1
}

void DialogueWindow::startDialogue()
{
    state = GameState::Dialogue;
    _dialogueStatus = true;
}

void DialogueWindow::update()
{
    if(state == GameState::Dialogue) {
        if (_inputMng.isKeyJustPressed(sf::Keyboard::Enter)) {
            _frameId++;
        }
        
        if (_frameId > _maxFrameId) {
            state = GameState::Playing;
            _dialogueStatus = false;
        }
    }
}

void DialogueWindow::drawInterface(sf::RenderWindow& window)
{
    //отрисовка пнг с нпс на весь экран в соответсвии с _frameId
    
    // по _frameId в json загружаем спрайт background
    // отрисовываем background, textWindow и в рамках 
}