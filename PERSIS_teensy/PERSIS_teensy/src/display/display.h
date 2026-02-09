#ifndef DISPLAY_H
#define DISPLAY_H

class Display
{
public:
    Display(){};

    void setup();
    void showText(String text);
    void showText(String text, int x, int y);
    void clearDisplay();
    void loop();
};

#endif
