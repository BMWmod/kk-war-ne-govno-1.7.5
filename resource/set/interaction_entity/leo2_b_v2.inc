;Leopard 2A4 and 2A6 of Ukraine and the captured Turkish 2A4, second models (31.12.2026). Needs cage_ukr.inc before it (macro "cage_ukr": folding net shell)
;two entries of one name, because the macro has an "on spawn" of its own and one entry takes every event once. The coat of its own on every map: {texMod desert} and the like of a map repaint everything that is bought there
{"leopard_2a4_dz_v2" ("cage_ukr")}
{"leopard_2a4_dz_v2" {on spawn {delay 0.2 {tex_mod "ua2a4"}}}}
{"leopard_2a6_dz_v2" ("cage_ukr")}
{"leopard_2a6_dz_v2" {on spawn {delay 0.2 {tex_mod "ua2a6"}}}}
{"leopard_2a0_v2" {on spawn {delay 0.2 {tex_mod "isis"}}}}
