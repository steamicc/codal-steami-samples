// Ce que les exemples calculent sans la carte. Aucune bibliotheque : g++ et assert suffisent.
#undef NDEBUG
#include <cassert>
#include <cstdio>

#include "frequency.h"
#include "text.h"

int main()
{
    // Les zeros apres la virgule comptent, et le signe d'un nombre entre -1 et 0 aussi.
    assert(decimal(3.05F, 2) == "3.05");
    assert(decimal(-0.5F, 2) == "-0.50");
    assert(decimal(1013.0F, 2) == "1013.00");
    assert(decimal(87.0F, 0) == "87");

    assert(padded(440, 5) == "00440");
    assert(padded(123456, 5) == "123456");

    Frequency frequency;
    assert(frequency.hertz() == 440 && frequency.rank() == 2);
    assert(frequency.up() && frequency.hertz() == 540);
    assert(frequency.down() && frequency.down() && frequency.hertz() == 340);
    for (int i = 0; i < 3; i++) assert(frequency.down());
    assert(frequency.hertz() == 40);
    assert(!frequency.down());

    // Jamais 0 Hz : la periode serait une division par zero.
    frequency.right();
    for (int i = 0; i < 3; i++) assert(frequency.down());
    assert(frequency.hertz() == 10);
    assert(!frequency.down() && frequency.hertz() == 10);

    // Le curseur reste sous les 5 chiffres affiches, et un chiffre s'arrete a 9.
    for (int i = 0; i < 9; i++) frequency.left();
    assert(frequency.rank() == 4);
    for (int i = 0; i < 9; i++) assert(frequency.up());
    assert(!frequency.up() && frequency.hertz() == 90010);
    for (int i = 0; i < 9; i++) frequency.right();
    assert(frequency.rank() == 0);

    puts("OK");
}
