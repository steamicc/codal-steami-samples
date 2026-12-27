#pragma once

// Une frequence de 5 chiffres, reglee chiffre par chiffre. rank 0 est le chiffre des unites.
class Frequency {
  public:
    static constexpr unsigned DIGITS = 5;

    unsigned hertz() const { return value; }
    unsigned rank() const { return selected; }

    void left()
    {
        if (selected + 1 < DIGITS) selected++;
    }

    void right()
    {
        if (selected > 0) selected--;
    }

    // Vrai si le chiffre a change : il reste entre 0 et 9, et la frequence n'est jamais nulle.
    bool up() { return digit() < 9 && set(value + step()); }
    bool down() { return digit() > 0 && set(value - step()); }

  private:
    unsigned value    = 440;
    unsigned selected = 2;

    unsigned step() const
    {
        unsigned result = 1;
        for (unsigned i = 0; i < selected; ++i) result *= 10;
        return result;
    }

    unsigned digit() const { return value / step() % 10; }

    bool set(unsigned hertz)
    {
        if (hertz == 0) return false;
        value = hertz;
        return true;
    }
};
