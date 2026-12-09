#ifndef DIALOGUEWINDOW_H
#define DIALOGUEWINDOW_H
#include "Systems/UIElement.h"
#include "Core/InputManager.h"
#include "Core/Game.h"

struct ctxDialogue{
    bool isDialogue;
    bool isDefaultDialogue;
};

class DialogueWindow : public UIElement
{
public:
    DialogueWindow(std::string npcName, ctxDialogue& ctx, ResourceManager& resMng, InputManager& inputMng);
    ~DialogueWindow() = default;
    void startDialogue();
    void update() override;
    void drawInterface(sf::RenderWindow& window) override;
private:
    InputManager& _inputMng;
    ctxDialogue& _ctx;
    int _frameId;
    int _maxFrameId;
    sf::Sprite _background;
    sf::Sprite _textWindow;
    json _description;
};

#endif // DIALOGUEWINDOW_H