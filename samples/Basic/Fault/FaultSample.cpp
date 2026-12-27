// Every sample is compiled whatever the one chosen: this one needs the value of FAULT_SAMPLE.
#ifdef FAULT_SAMPLE

#include "FaultSample.h"

#include <cstdio>

#include "codal_target_hal.h"

// Provoque une faute, expres, deux secondes apres le demarrage : la carte doit alors ecrire sur le
// port serie un rapport (« *** CODAL FAULT » ou « *** CODAL PANIC ») et le repeter toutes les trois
// secondes. La valeur donnee a FAULT_SAMPLE dans codal.json choisit la faute :
//   1  appel d'une fonction a l'adresse 0 (pointeur de fonction nul)
//   2  ecriture a une adresse sans memoire
//   3  debordement de la pile (recursion sans fin)
//   4  panique (target_panic)

// Rien ne doit etre simplifie ici, meme si la cible passe un jour en -O2.
#pragma GCC optimize("O0")

static volatile uint32_t sink;

static uint32_t recurse(uint32_t depth)
{
    volatile uint8_t block[64];
    block[0] = (uint8_t)depth;
    sink += block[0];
    return recurse(depth + 1) + block[0];
}

void FaultSample(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    printf("\r\n");
    printf("*******************************************\r\n");
    printf("*   Demonstration du rapport de faute     *\r\n");
    printf("*******************************************\r\n");
    printf("Faute numero %d dans deux secondes.\r\n", (int)FAULT_SAMPLE);

    steami.sleep(2'000);

    switch (FAULT_SAMPLE) {
        default:
        case 1: {
            void (*volatile function)() = nullptr;
            function();
            break;
        }
        case 2: {
            volatile uint32_t* address = (volatile uint32_t*)0x60000000;
            *address                   = 42;
            break;
        }
        case 3:
            recurse(0);
            break;
        case 4:
            target_panic(123);
            break;
    }

    printf("Pas de faute : ce message ne devrait pas s'afficher.\r\n");
    while (true) steami.sleep(1'000);
}

#endif  // FAULT_SAMPLE
