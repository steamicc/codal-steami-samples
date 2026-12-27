#include "JacdacSample.h"

#include <cstdio>
#include <cstring>

#include "CodalJacdac.h"
#include "STM32SingleWireSerial.h"

using namespace codal;

namespace {

struct ServiceName {
    uint32_t serviceClass;
    const char* name;
    bool hasReading;  // the "reading" register (0x101) holds a value worth printing
};

const ServiceName SERVICES[] = {
    {0x1473A263, "button", false},        {0x10FA29C9, "rotary encoder", true}, {0x1F274746, "potentiometer", true},
    {0x17DC9A1C, "light level", true},    {0x12FE180F, "magnetic field", true}, {0x1421BAC7, "temperature", true},
    {0x16C810B8, "humidity", true},       {0x141A6B8A, "distance", true},       {0x1F140409, "accelerometer", false},
    {0x1D4AA3B3, "soil moisture", true},  {0x126C4CB2, "reflected light", true}, {0x1609D4F0, "LED", false},
    {0x126F00E0, "LED strip", false},     {0x183FE656, "relay", false},         {0x12FC9103, "servo", false},
    {0x183FC4A2, "vibration motor", false}, {0x1FA4C95A, "power", false},
};

constexpr uint16_t EVENT_MASK      = 0x8000;
constexpr uint8_t BUTTON_EVT_DOWN  = 0x01;
constexpr uint8_t BUTTON_EVT_UP    = 0x02;
constexpr uint32_t BUTTON_CLASS    = 0x1473A263;

Jacdac* bus = nullptr;

const ServiceName* nameOf(uint32_t serviceClass)
{
    for (const ServiceName& s : SERVICES) {
        if (s.serviceClass == serviceClass) return &s;
    }
    return nullptr;
}

// The device id as the other STeaMi libraries (MicroPython, Arduino) build it: the first eight
// bytes of the unique id of the microcontroller.
uint64_t boardId()
{
    return ((uint64_t)HAL_GetUIDw1() << 32) | HAL_GetUIDw0();
}

void printId(uint64_t id)
{
    printf("%08lX%08lX", (unsigned long)(id >> 32), (unsigned long)(id & 0xFFFFFFFF));
}

// The announce of a module starts with a counter: 1 after a start, then up to 15. A counter that
// goes back means that the module restarted.
void watchRestarts(const jd_packet_t* packet)
{
    static uint64_t ids[JACDAC_MAX_DEVICES];
    static uint8_t counters[JACDAC_MAX_DEVICES];
    static uint16_t restarts[JACDAC_MAX_DEVICES];
    static int known = 0;

    const uint8_t counter = packet->data[0] & 0x0F;
    int i                 = 0;
    while (i < known && ids[i] != packet->device_identifier) i++;
    if (i == JACDAC_MAX_DEVICES) return;
    if (i == known) {
        ids[known++] = packet->device_identifier;
    }
    else if (counter < counters[i]) {
        printf("  redemarrage ");
        printId(packet->device_identifier);
        printf(": %u\r\n", ++restarts[i]);
    }
    counters[i] = counter;
}

// Called for every packet: prints the restarts of the modules and the button events.
void onPacket(jd_packet_t* packet, void*)
{
    if (!(packet->flags & JD_FRAME_FLAG_COMMAND) && packet->service_number == 0 && packet->service_command == 0 &&
        packet->service_size >= 4) {
        watchRestarts(packet);
        return;
    }

    if ((packet->flags & JD_FRAME_FLAG_COMMAND) || !(packet->service_command & EVENT_MASK)) return;

    const JacdacDevice* device = bus->find(packet->device_identifier);
    if (device == nullptr || packet->service_number >= device->serviceCount) return;
    if (device->services[packet->service_number] != BUTTON_CLASS) return;

    const uint8_t code = packet->service_command & 0xFF;
    if (code != BUTTON_EVT_DOWN && code != BUTTON_EVT_UP) return;

    // Un module envoie chaque evenement trois fois, avec le meme compteur (bits 8 a 14 de la
    // commande) : les copies ne sont affichees qu'une fois.
    static uint64_t lastDevice[4];
    static uint16_t lastCommand[4];
    static uint8_t next;
    for (int i = 0; i < 4; i++) {
        if (lastDevice[i] == packet->device_identifier) {
            if (lastCommand[i] == packet->service_command) return;
            lastCommand[i] = packet->service_command;
            goto fresh;
        }
    }
    lastDevice[next]  = packet->device_identifier;
    lastCommand[next] = packet->service_command;
    next              = (next + 1) % 4;
fresh:

    printf("  button ");
    printId(device->id);
    printf(code == BUTTON_EVT_DOWN ? ": down\r\n" : ": up\r\n");
}

void printDevice(Jacdac& jacdac, const JacdacDevice& device)
{
    printf("  ");
    printId(device.id);
    printf(":");

    for (int i = 1; i < device.serviceCount; i++) {
        const ServiceName* service = nameOf(device.services[i]);
        if (service == nullptr) {
            printf(" [0x%08lX]", (unsigned long)device.services[i]);
            continue;
        }
        printf(" [%s", service->name);
        if (service->hasReading) {
            uint8_t value[8] = {};
            const int n      = jacdac.readRegister(device, i, JD_REG_READING, value, sizeof(value));
            if (n <= 0) {
                printf(": no answer");
            }
            else {
                printf(":");
                for (int b = 0; b < n; b++) printf(" %02X", value[b]);
            }
        }
        printf("]");
    }
    printf("\r\n");
}

}  // namespace

void JacdacSample_main(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    // static: about 1 kB that the stack of the main fiber does not have to carry
    static STM32SingleWireSerial line(steami.io.jacdacTx);
    line.setBreakAfterDMA(true);  // the modules want the end pulse right after the last byte
    static Jacdac jacdac(line, boardId());
    bus = &jacdac;

    printf("\r\n");
    printf("*******************************************\r\n");
    printf("*        Demonstration de Jacdac          *\r\n");
    printf("*******************************************\r\n");
    printf("Carte: ");
    printId(jacdac.deviceId());
    printf("\r\n");

    jacdac.onPacket(onPacket);
    jacdac.start();

    while (true) {
        steami.sleep(1'000);

        // les trames recues sont aussi traitees ici, sans attendre un evenement
        jacdac.process();

        const jd_diagnostics_t& d = jacdac.diagnostics();
        printf("annonces %lu, emis %lu, refus %lu | ", (unsigned long)jacdac.announceCount(),
               (unsigned long)d.packets_sent, (unsigned long)jacdac.sendFailureCount());
        printf("%d module(s) | recus %lu, perdus %lu | erreurs: ligne %lu, uart %lu, delai %lu\r\n", jacdac.deviceCount(),
               (unsigned long)d.packets_received, (unsigned long)d.packets_dropped, (unsigned long)d.bus_lo_error,
               (unsigned long)d.bus_uart_error, (unsigned long)d.bus_timeout_error);

        for (int i = 0; i < jacdac.deviceCount(); i++) {
            // a copy: the table moves while readRegister() waits
            const JacdacDevice device = *jacdac.device(i);
            printDevice(jacdac, device);
        }
    }
}
