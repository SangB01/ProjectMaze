#pragma once

#include <Level/Level.h>
#include <string>
#include <vector>
#include <memory>

struct MainMenuItem
{
    using OnSelected = void(*)();

    MainMenuItem(
        const std::wstring& text,
        OnSelected onSelected
    )
        : text(text),
        onSelected(onSelected)
    {
    }

    std::wstring text;

    OnSelected onSelected = nullptr;
};

class MainMenuLevel : public Craft::Level
{
public:
    MainMenuLevel();

private:
    virtual void Tick(float deltaTime) override;
    virtual void Draw() override;

private:
    int currentIndex = 0;

    Craft::Color selectedColor = Craft::Color::Green;
    Craft::Color unselectedColor = Craft::Color::White;

    std::vector<std::unique_ptr<MainMenuItem>> itemList;
};