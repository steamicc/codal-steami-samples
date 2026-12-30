
#include "samples.h"

#include <cstdio>

// Les adresses qui répondent sur le bus I2C interne, sur 7 bits.

namespace {

// Les autres adresses sont réservées par la norme I2C. Interroger 0x7E peut bloquer le bus d'une V1b.
constexpr unsigned PLUS_BASSE = 0x08;
constexpr unsigned PLUS_HAUTE = 0x77;

}  // namespace

void i2cInterne(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    steami.sleep(1'000);

    printf("\r\n");
    printf("*******************************************\r\n");
    printf("*               Scanner I2C               *\r\n");
    printf("*******************************************\r\n");

    codal::STM32I2C& i2c = steami.i2cInt;

    steami.sleep(2'000);

    printf("0x  00  01  02  03  04  05  06  07  08  09  0A  0B  0C  0D  0E  0F\r\n");
    for (unsigned ligne = 0x00; ligne <= PLUS_HAUTE; ligne += 0x10) {
        printf("%02X ", ligne);
        for (unsigned adresse = ligne; adresse < ligne + 0x10; adresse++) {
            if (adresse < PLUS_BASSE || adresse > PLUS_HAUTE) {
                printf("    ");
            }
            else if (i2c.isDeviceAvailable(static_cast<uint8_t>(adresse << 1))) {
                printf(" %02X ", adresse);
            }
            else {
                printf(" -- ");
            }
        }
        printf("\r\n");
    }

    while (true);
}
