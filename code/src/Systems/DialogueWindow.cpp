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

    "default": {
        "name": "king",
        "background": "talk_king.png",
        "text": "go... get out..."
    }
}

*/


DialogueWindow::DialogueWindow(std::string npcName, ctxDialogue& ctx, ResourceManager& resMng, InputManager& inputMng) :
    UIElement(resMng), _inputMng(inputMng), _ctx(ctx), _frameId(1)
{
    _description = _resMng.getLevelDialogue(npcName);
    _textWindow.setTexture(_resMng.getGlobalTexture("text_box"));
    _textWindow.setTextureRect(sf::IntRect(0, 0, 497, 96));
    _textWindow.setPosition(72, 375);
    _maxFrameId = _description.size() - 1; 
}

void DialogueWindow::startDialogue()
{
    state = GameState::Dialogue;
    _ctx.isDialogue = true;
}

void DialogueWindow::update()
{
    if(_ctx.isDialogue) {
        if (_inputMng.isKeyJustPressed(sf::Keyboard::Enter)) {
            _frameId++;

            if (_frameId > _maxFrameId) {
                state = GameState::Playing;
                _ctx.isDialogue = false;
                _ctx.isDefaultDialogue = true;
            }
        }
    }
}

void DialogueWindow::drawInterface(sf::RenderWindow& window)
{
    if(_ctx.isDialogue) {
        if(_ctx.isDefaultDialogue) 
            _background.setTexture(_resMng.getLevelTexture(_description.at("default").at("background")));
        else
            _background.setTexture(_resMng.getLevelTexture(_description.at(std::to_string(_frameId)).at("background")));
        window.draw(_background);
        window.draw(_textWindow);
        // отрисовываем  текст
    }
}