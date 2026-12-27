#include "screens.h"

#include "buttons.h"
#include "frequency.h"
#include "text.h"

// Les fonctions donnees au MCP23009E se servent des variables de l'ecran : il faut les retirer toutes avant d'en sortir.
static void release_dpad(codal::MCP23009E& mcp)
{
    for (uint8_t gp : {MCP_GP_UP, MCP_GP_BOTTOM, MCP_GP_LEFT, MCP_GP_RIGHT}) mcp.disableInterrupt(gp);
}

void buzzer_screen(codal::STeaMi& steami, codal::SSD1327& ssd, codal::MCP23009E& mcp)
{
    codal::STM32Pin& buzzer = steami.io.speaker;
    Frequency frequency;

    auto play = [&]() {
        buzzer.setAnalogPeriodUs(1'000'000 / frequency.hertz());
        buzzer.setAnalogValue(255);
    };

    mcp.interruptOnFalling(MCP_GP_UP, [&]() {
        if (frequency.up()) play();
    });
    mcp.interruptOnFalling(MCP_GP_BOTTOM, [&]() {
        if (frequency.down()) play();
    });
    mcp.interruptOnFalling(MCP_GP_LEFT, [&]() { frequency.left(); });
    mcp.interruptOnFalling(MCP_GP_RIGHT, [&]() { frequency.right(); });

    play();

    while (!click_button(&steami.io.buttonMenu)) {
        const std::string label = "Freq: ";
        const std::string cursor(label.size() + Frequency::DIGITS - 1 - frequency.rank(), ' ');

        ssd.fill(0x00);
        ssd.drawText(label + padded(frequency.hertz(), Frequency::DIGITS) + "Hz", 15, 40, 0xFF);
        ssd.drawText(cursor + "^", 15, 48, 0xFF);
        ssd.drawText("< / >: change digit", 5, 66, 0xFF);
        ssd.drawText("^ / v: in/decrease", 5, 75, 0xFF);
        ssd.show();

        codal::fiber_sleep(100);
    }

    release_dpad(mcp);
    buzzer.setAnalogValue(0);
}

void rgb_screen(codal::STeaMi& steami, codal::SSD1327& ssd, codal::MCP23009E& mcp)
{
    codal::STM32Pin* const leds[] = {&steami.io.ledRed, &steami.io.ledGreen, &steami.io.ledBlue};
    bool on[]                     = {false, false, false};
    uint8_t line                  = 0;

    mcp.interruptOnFalling(MCP_GP_BOTTOM, [&]() {
        if (line < 2) line++;
    });
    mcp.interruptOnFalling(MCP_GP_UP, [&]() {
        if (line > 0) line--;
    });

    while (!click_button(&steami.io.buttonMenu)) {
        if (click_button(&steami.io.buttonA)) {
            on[line] = !on[line];
            leds[line]->setDigitalValue(on[line] ? 1 : 0);
        }

        ssd.fill(0x00);
        ssd.drawText("Toggle Red LED", 15, 51, 0xFF);
        ssd.drawText("Toggle Green LED", 15, 60, 0xFF);
        ssd.drawText("Toggle Blue LED", 15, 69, 0xFF);
        ssd.drawText(">", 5, line * 9 + 51, 0xFF);
        ssd.show();

        codal::fiber_sleep(1);
    }

    release_dpad(mcp);
    for (codal::STM32Pin* led : leds) led->setDigitalValue(0);
}
