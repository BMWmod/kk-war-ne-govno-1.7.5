;M1A1SA of Ukraine and the captured Iraqi M1A1M, second model (31.12.2026). Needs cage_ukr.inc before it (macro "cage_ukr": folding net shell; file of the Ukrainian Leopards)
;two entries of one name, because the macro has an "on spawn" of its own and one entry takes every event once. The coat of its own on every map: {texMod desert} and the like of a map repaint everything that is bought there
{"m1a1sa_ukr_v2" ("cage_ukr")}
{"m1a1sa_ukr_v2" {on spawn {delay 0.2 {tex_mod "ukr"}}}}
{"m1a1m_isis_v2" {on spawn {delay 0.2 {tex_mod "irq"}}}}
