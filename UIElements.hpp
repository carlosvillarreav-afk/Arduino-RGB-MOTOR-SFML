#ifndef UI_ELEMENTS_HPP
#define UI_ELEMENTS_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cmath>

using namespace std;
using namespace sf;

/**
 * @brief Componente Botón interactivo moderno para SFML con soporte de hover, clic y estado activo.
 */
class Button {
private:
    RectangleShape shape;
    Text label;
    CircleShape dotIndicator;
    bool hasDot;
    Color normalColor;
    Color hoverColor;
    Color activeColor;
    Color textColor;
    bool isHovered;
    bool isActive;

public:
    Button(float x, float y, float width, float height, const string& textStr, const Font& font, unsigned int charSize = 15)
        : hasDot(false),
          normalColor(Color(32, 36, 52)),
          hoverColor(Color(52, 58, 84)),
          activeColor(Color(79, 70, 229)), // Indigo vibrante
          textColor(Color(240, 243, 250)),
          isHovered(false),
          isActive(false) {
        
        shape.setPosition(x, y);
        shape.setSize(Vector2f(width, height));
        shape.setFillColor(normalColor);
        shape.setOutlineThickness(1.5f);
        shape.setOutlineColor(Color(55, 62, 88));

        label.setFont(font);
        label.setString(textStr);
        label.setCharacterSize(charSize);
        label.setFillColor(textColor);
        centerContent();
    }

    void setDotColor(Color dotColor) {
        hasDot = true;
        dotIndicator.setRadius(5.0f);
        dotIndicator.setOrigin(5.0f, 5.0f);
        dotIndicator.setFillColor(dotColor);
        centerContent();
    }

    void centerContent() {
        FloatRect bounds = label.getLocalBounds();
        Vector2f pos = shape.getPosition();
        Vector2f size = shape.getSize();

        if (hasDot) {
            float totalWidth = bounds.width + 20.0f;
            float startX = pos.x + (size.x - totalWidth) / 2.0f;
            dotIndicator.setPosition(startX + 5.0f, pos.y + size.y / 2.0f);
            label.setOrigin(bounds.left, bounds.top + bounds.height / 2.0f);
            label.setPosition(startX + 18.0f, pos.y + size.y / 2.0f);
        } else {
            label.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
            label.setPosition(pos.x + size.x / 2.0f, pos.y + size.y / 2.0f);
        }
    }

    void setColors(Color normal, Color hover, Color active) {
        normalColor = normal;
        hoverColor = hover;
        activeColor = active;
    }

    void setActive(bool active) {
        isActive = active;
    }

    bool getActive() const {
        return isActive;
    }

    void setString(const string& textStr) {
        label.setString(textStr);
        centerContent();
    }

    bool handleEvent(const Event& event, const RenderWindow& window) {
        Vector2i mousePos = Mouse::getPosition(window);
        Vector2f mouseWorldPos = window.mapPixelToCoords(mousePos);
        isHovered = shape.getGlobalBounds().contains(mouseWorldPos);

        if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
            if (isHovered) {
                return true;
            }
        }
        return false;
    }

    void update() {
        if (isActive) {
            shape.setFillColor(activeColor);
            shape.setOutlineColor(Color(129, 140, 248));
        } else if (isHovered) {
            shape.setFillColor(hoverColor);
            shape.setOutlineColor(Color(99, 102, 241));
        } else {
            shape.setFillColor(normalColor);
            shape.setOutlineColor(Color(55, 62, 88));
        }
    }

    void draw(RenderWindow& window) {
        update();
        window.draw(shape);
        if (hasDot) {
            window.draw(dotIndicator);
        }
        window.draw(label);
    }

    Vector2f getPosition() const { return shape.getPosition(); }
    Vector2f getSize() const { return shape.getSize(); }
};

/**
 * @brief Componente Slider moderno con feedback numérico, riel coloreado y soporte de arrastre suave.
 */
class Slider {
private:
    float x, y, width, height;
    int minValue;
    int maxValue;
    int currentValue;
    bool isDragging;
    bool valueChanged;

    RectangleShape trackBackground;
    RectangleShape trackFill;
    CircleShape thumbHalo;
    CircleShape thumbOuter;
    CircleShape thumbInner;

    RectangleShape valueBadge;
    Text titleText;
    Text valueText;
    Color accentColor;

    void updatePositionsAndValues() {
        float ratio = static_cast<float>(currentValue - minValue) / static_cast<float>(maxValue - minValue);
        ratio = max(0.0f, min(1.0f, ratio));

        // Actualizar barra de relleno
        trackFill.setSize(Vector2f(width * ratio, height));

        // Actualizar posición de la manija (Thumb)
        float thumbX = x + (width * ratio);
        float thumbY = y + height / 2.0f;
        thumbHalo.setPosition(thumbX, thumbY);
        thumbOuter.setPosition(thumbX, thumbY);
        thumbInner.setPosition(thumbX, thumbY);

        // Actualizar texto numérico dentro del badge
        stringstream ss;
        ss << currentValue;
        valueText.setString(ss.str());
        
        FloatRect valBounds = valueText.getLocalBounds();
        valueText.setOrigin(valBounds.left + valBounds.width / 2.0f, valBounds.top + valBounds.height / 2.0f);
        valueText.setPosition(x + width - 25.0f, y - 16.0f);

        valueBadge.setPosition(x + width - 55.0f, y - 28.0f);
    }

public:
    Slider(float x, float y, float width, float height, int minVal, int maxVal, int initialVal,
           const string& title, const Font& font, Color accent = Color(79, 70, 229))
        : x(x), y(y), width(width), height(height),
          minValue(minVal), maxValue(maxVal), currentValue(initialVal),
          isDragging(false), valueChanged(false), accentColor(accent) {

        // Track de fondo
        trackBackground.setPosition(x, y);
        trackBackground.setSize(Vector2f(width, height));
        trackBackground.setFillColor(Color(24, 28, 40));
        trackBackground.setOutlineThickness(1.5f);
        trackBackground.setOutlineColor(Color(45, 52, 74));

        // Track de relleno activo
        trackFill.setPosition(x, y);
        trackFill.setSize(Vector2f(0.0f, height));
        trackFill.setFillColor(accentColor);

        // Thumb multicapa para efecto visual premium
        float thumbRadius = height * 0.9f;
        
        thumbHalo.setRadius(thumbRadius + 5.0f);
        thumbHalo.setOrigin(thumbRadius + 5.0f, thumbRadius + 5.0f);
        thumbHalo.setFillColor(Color(accentColor.r, accentColor.g, accentColor.b, 60));

        thumbOuter.setRadius(thumbRadius);
        thumbOuter.setOrigin(thumbRadius, thumbRadius);
        thumbOuter.setFillColor(Color(250, 252, 255));
        thumbOuter.setOutlineThickness(2.0f);
        thumbOuter.setOutlineColor(accentColor);

        thumbInner.setRadius(thumbRadius * 0.45f);
        thumbInner.setOrigin(thumbRadius * 0.45f, thumbRadius * 0.45f);
        thumbInner.setFillColor(accentColor);

        // Título del Slider
        titleText.setFont(font);
        titleText.setString(title);
        titleText.setCharacterSize(15);
        titleText.setStyle(Text::Bold);
        titleText.setFillColor(Color(230, 235, 245));
        titleText.setPosition(x, y - 26.0f);

        // Badge para el valor numérico
        valueBadge.setSize(Vector2f(55.0f, 24.0f));
        valueBadge.setFillColor(Color(28, 32, 48));
        valueBadge.setOutlineThickness(1.2f);
        valueBadge.setOutlineColor(accentColor);

        // Valor numérico
        valueText.setFont(font);
        valueText.setCharacterSize(14);
        valueText.setStyle(Text::Bold);
        valueText.setFillColor(Color(255, 255, 255));

        setValue(initialVal);
    }

    void setAccentColor(Color color) {
        accentColor = color;
        trackFill.setFillColor(accentColor);
        thumbHalo.setFillColor(Color(accentColor.r, accentColor.g, accentColor.b, 60));
        thumbOuter.setOutlineColor(accentColor);
        thumbInner.setFillColor(accentColor);
        valueBadge.setOutlineColor(accentColor);
    }

    bool handleEvent(const Event& event, const RenderWindow& window) {
        valueChanged = false;
        Vector2i mousePixel = Mouse::getPosition(window);
        Vector2f mousePos = window.mapPixelToCoords(mousePixel);

        // Área amplia de interacción para agarre cómodo
        FloatRect interactionArea(x - 20.0f, y - 20.0f, width + 40.0f, height + 40.0f);

        if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
            if (interactionArea.contains(mousePos)) {
                isDragging = true;
                applyMousePosition(mousePos.x);
            }
        } else if (event.type == Event::MouseButtonReleased && event.mouseButton.button == Mouse::Left) {
            if (isDragging) {
                isDragging = false;
            }
        } else if (event.type == Event::MouseMoved) {
            if (isDragging) {
                applyMousePosition(mousePos.x);
            }
        }

        return valueChanged;
    }

    void applyMousePosition(float mouseX) {
        float clampedX = max(x, min(x + width, mouseX));
        float ratio = (clampedX - x) / width;
        int newVal = static_cast<int>(round(minValue + ratio * (maxValue - minValue)));
        newVal = max(minValue, min(maxValue, newVal));

        if (newVal != currentValue) {
            currentValue = newVal;
            valueChanged = true;
            updatePositionsAndValues();
        }
    }

    int getValue() const { return currentValue; }

    void setValue(int val) {
        val = max(minValue, min(maxValue, val));
        if (val != currentValue) {
            currentValue = val;
            valueChanged = true;
        }
        updatePositionsAndValues();
    }

    bool hasChanged() const { return valueChanged; }

    void draw(RenderWindow& window) {
        window.draw(trackBackground);
        window.draw(trackFill);
        if (isDragging) {
            window.draw(thumbHalo);
        }
        window.draw(thumbOuter);
        window.draw(thumbInner);
        window.draw(titleText);
        window.draw(valueBadge);
        window.draw(valueText);
    }
};

/**
 * @brief Panel contenedor estilizado para agrupar secciones en la GUI.
 */
class Card {
private:
    RectangleShape background;

public:
    Card(float x, float y, float width, float height, Color bg = Color(20, 23, 34), Color border = Color(38, 44, 64)) {
        background.setPosition(x, y);
        background.setSize(Vector2f(width, height));
        background.setFillColor(bg);
        background.setOutlineThickness(1.5f);
        background.setOutlineColor(border);
    }

    void draw(RenderWindow& window) {
        window.draw(background);
    }

    Vector2f getPosition() const { return background.getPosition(); }
    Vector2f getSize() const { return background.getSize(); }
};

#endif // UI_ELEMENTS_HPP
