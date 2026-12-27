import time, machine
from im34dt05 import IMP34DT05
mic = IMP34DT05()
print("MESURE MICROPYTHON", machine.freq()[0])
def mesure(nom, start):
    mic.set_level_window_ms(10)
    v = []
    t = time.ticks_ms()
    ok = start()
    t1 = time.ticks_diff(time.ticks_ms(), t)
    while len(v) < 80 and time.ticks_diff(time.ticks_ms(), t) < 2000:
        if mic.level_ready():
            r = mic.level()
            v.append((time.ticks_diff(time.ticks_ms(), t), r[3]))
    print(nom, "ok", ok, "pret a", t1, "ms, slot", mic.slot())
    print("  ms:dB", " ".join("%d:%.1f" % x for x in v))
mesure("FROID", mic.begin)
for _ in range(3):
    mic.end(); time.sleep_ms(2000); mesure("BEGIN_2s", mic.begin)
for a in (2000, 200, 20):
    for _ in range(2):
        mic.power_off(); time.sleep_ms(a); mesure("POWERON %d" % a, mic.power_on)
mic.end()
print("FIN")
