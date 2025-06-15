#include "Slot.h"

#include <sstream>

#include "Hotbar.h"
#include "../entityHandler.h"
#include "InventoryManager.h"

void Slot::setItem(const std::shared_ptr<Item>& _item)
{
    //Set the item in the slot
    item = _item;
    if (item->id != Items::None) //Check if the item is empty
    {
        hasItem = true;
    }
    else
    {
        hasItem = false;
    }
}

void Slot::setAmount(const int _amount)
{
    //Set the _amount of the item in the slot
    if (_amount <= item->maxStackSize)
    {
        amount = _amount;
    }
    else
    {
        amount = this->item->maxStackSize;
    }
}

std::shared_ptr<Item> Slot::getItem() const
{
    //Get the item in the slot
    return item;
}

int Slot::getAmount() const
{
    //Get the amount of the item in the slot
    return amount;
}

void Slot::drawSlot(const float x, const float y, const float SlotSize, sf::RenderWindow& window)
{
    const sf::Color slotColor(190, 190, 190);
    inventorySlot.setSize(sf::Vector2f(SlotSize, SlotSize));
    inventorySlot.setPosition(x, y);
    inventorySlot.setFillColor(slotColor);
    inventorySlot.setOutlineThickness(2.f);
    inventorySlot.setOutlineColor(sf::Color::White);
    window.draw(inventorySlot);
}

void Slot::swapWith(Slot& other)
{
    std::swap(hasItem, other.hasItem);
    std::swap(item, other.item);
    std::swap(amount, other.amount);
}


void Slot::drawItem(const float x, const float y, const float SlotSize, sf::RenderWindow& window,
                    const sf::Event& event)
{
    if (hasItem)
    {
        static sf::Clock hoverClock;
        static const Slot *lastHoveredSlot { nullptr };

        const sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        if (!isDragging)
        {
            item->render(window, x + SlotSize / 2, y + SlotSize / 2);
        }

        if (inventorySlot.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))
            // Drag-and-Drop-Logic
            const sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        const sf::Vector2f mouseWorldPos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        if (inventorySlot.getGlobalBounds().contains(mouseWorldPos))
        {
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                if (!inventory.isAnySlotDragging())
                {
                    isDragging = true;
                    dragOffset = {
                    static_cast<int>(mouseWorldPos.x - item->getPosition().x),
                    static_cast<int>(mouseWorldPos.y - item->getPosition().y)
                    };
                }
            }
            else
            {
                if (lastHoveredSlot != this)
                {
                    hoverClock.restart();
                    lastHoveredSlot = this;
                }

                if (hoverClock.getElapsedTime().asSeconds() > 1.0f)
                {
                    //Hover Effect to display item information
                    //Display details based on the item type
                    std::string itemInfo { item->name };
                    if (item->type != ITEM_TYPE::AMMO)
                    {
                        if (std::string additionalInfo { item->getAdditionalDisplayInfo() }; !additionalInfo.empty())
                        {
                            itemInfo += "\n" + additionalInfo;
                        }
                    }
                    if (item->maxStackSize > 1)
                    {
                        itemInfo += "\nAmount: " + std::to_string(amount);
                    }
                    itemInfo += "\n" + item->getDisplayEffects();
                    std::istringstream iss(itemInfo);
                    std::string line;
                    int lineCounter = 0;
                    float maxLineWidth = 0.0f;
                    font.loadFromFile("../../assets/fonts/arial.ttf");
                    label.setFont(font);
                    label.setCharacterSize(16);
                    label.setFillColor(sf::Color::Black);
                    while (std::getline(iss, line))
                    {
                        label.setString(line);
                        if (float lineWidth = label.getLocalBounds().width; lineWidth > maxLineWidth)
                            maxLineWidth = lineWidth;
                        ++lineCounter;
                    }
                    constexpr int lineHeight = 20;
                    constexpr int horizontalPadding = 16;
                    constexpr int verticalPadding = 8;

                    float hoverWidth = maxLineWidth + horizontalPadding;
                    float hoverHeight = lineCounter * lineHeight + verticalPadding;

                    sf::RectangleShape hoverRect(sf::Vector2f(hoverWidth, hoverHeight));
                    hoverRect.setFillColor(sf::Color(220, 220, 220, 220));
                    hoverRect.setOutlineThickness(1.f);
                    hoverRect.setOutlineColor(sf::Color::Black);
                    hoverRect.setPosition(x, y - hoverHeight);
                    window.draw(hoverRect);

                    iss.clear();
                    iss.seekg(0);
                    int currentLineHeight = 0;
                    while (std::getline(iss, line))
                    {
                        label.setString(line);
                        label.setPosition(x + horizontalPadding / 2,
                                          y - hoverHeight + verticalPadding / 2 + currentLineHeight);
                        window.draw(label);
                        currentLineHeight += lineHeight;
                    }
                }
            }
        }
        else
        {
            if (lastHoveredSlot == this)
            {
                lastHoveredSlot = nullptr;
            }
        }

        if (isDragging)
        {
            item->render(window, static_cast<float>(mouseWorldPos.x),
                         static_cast<float>(mouseWorldPos.y));
        }
        else
        {
            item->render(window, x + SlotSize / 2, y + SlotSize / 2);
        }

        if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left)
        {
            if (isDragging)
            {
                const int startSlot = inventory.getSlotIndex(*this);
                auto allInventories = InventoryManager::getAllInventories();
                //Iterating over all open inventories to find the one the target Slot belongs to
                for (const auto& [type, inv]: allInventories)
                {
                    for (int i = 0; i < inv->size; ++i)
                    {
                        inv->getSlot(i).isDragging = false;
                        if (inv->getSlot(i).inventorySlot.getGlobalBounds().contains(
                            static_cast<float>(mouseWorldPos.x), static_cast<float>(mouseWorldPos.y)))
                        {
                            Inventory::moveSlot(inventory, startSlot, *inv, i);
                            if (inventory.type == INVENTORY_TYPES::HOTBAR)
                            {
                                auto& hotbar = dynamic_cast<Hotbar&>(inventory);
                                auto activeSlotIndex = hotbar.getActiveSlotIndex();
                                //hotbar.setActiveSlotIndex(activeSlotIndex, hotbar.m_WorldId, entityHandler::getInstance().getPlayer());
                            }
                            if (inv->type == INVENTORY_TYPES::HOTBAR)
                            {
                                auto& hotbar = *dynamic_cast<Hotbar*>(inv);
                                auto activeSlotIndex = hotbar.getActiveSlotIndex();
                                //hotbar.setActiveSlotIndex(activeSlotIndex, hotbar.m_WorldId, entityHandler::getInstance().getPlayer());
                            }
                            break;
                        }
                    }
                }
                isDragging = false; //Reset the dragging state properly
            }
        }
    }
}
