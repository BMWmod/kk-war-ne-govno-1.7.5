; Only attached to Iranian ground vehicles. Keep the original finish for one spawn in four.
; Winter scenarios mark the vehicle before the delayed check, including on asphalt.
(define "irn_paint"
    {on spawn
        {tags add "irn_paint_pending"}
        {delay 0.4
            {if tagged "irn_snow"
                {tex_mod "%white"}
             else terrain_fx "snow"
                {tex_mod "%white"}
             else tex_mod "winter" "snow" "win" "win1" "win2" "win3"
                {tex_mod "%white"}
             else rand 0.75
                {if terrain_fx "sand"
                    {tex_mod "%desert"}
                 else tex_mod "sand" "desert"
                    {tex_mod "%desert"}
                 else
                    {tex_mod "%olive"}
                }
            }
            {tags remove "irn_paint_pending"}
            {tags remove "irn_snow"}
        }
    }
)
{"irn_paint_2c1_irn" ("irn_paint" olive(2c1_irn_g) desert(2c1_irn_s) white(2c1_irn_w))}
{"irn_paint_bmp2_iran" ("irn_paint" olive(bmp2_iran_g) desert(bmp2_iran_s) white(bmp2_iran_w))}
{"irn_paint_boragh_irn" ("irn_paint" olive(boragh_irn_g) desert(boragh_irn_s) white(boragh_irn_w))}
{"irn_paint_btr50_irn" ("irn_paint" olive(btr50_irn_g) desert(btr50_irn_s) white(btr50_irn_w))}
{"irn_paint_d30_irn" ("irn_paint" olive(d30_irn_g) desert(d30_irn_s) white(d30_irn_w))}
{"irn_paint_ee9_cascavel_irn" ("irn_paint" olive(ee9_cascavel_irn_g) desert(ee9_cascavel_irn_s) white(ee9_cascavel_irn_w))}
{"irn_paint_tosan_irn"
 {on spawn
  {tags add "irn_paint_pending"}
  {delay 0.4
   {if tagged "irn_snow" {tex_mod "tosan_irn_w"}
    else terrain_fx "snow" {tex_mod "tosan_irn_w"}
    else tex_mod "winter" "snow" "win" "win1" "win2" "win3" {tex_mod "tosan_irn_w"}
    else rand 0.33333 {tex_mod "tosan_irn_g"}
    else rand 0.5 {tex_mod "tosan_irn_s"}
   }
   {tags remove "irn_paint_pending"}
   {tags remove "irn_snow"}
  }
 }
}
{"irn_paint_fajr3_irn" ("irn_paint" olive(fajr3_irn_g) desert(fajr3_irn_s) white(fajr3_irn_w))}
{"irn_paint_fajr5_irn" ("irn_paint" olive(fajr5_irn_g) desert(fajr5_irn_s) white(fajr5_irn_w))}
{"irn_paint_falaq2_irn" ("irn_paint" olive(falaq2_irn_g) desert(falaq2_irn_s) white(falaq2_irn_w))}
{"irn_paint_haseb_irn" ("irn_paint" olive(haseb_irn_g) desert(haseb_irn_s) white(haseb_irn_w))}
{"irn_paint_hm20_irn" ("irn_paint" olive(hm20_irn_g) desert(hm20_irn_s) white(hm20_irn_w))}
{"irn_paint_irn_supply" ("irn_paint" olive(irn_supply_g) desert(irn_supply_s) white(irn_supply_w))}
{"irn_paint_m109a1b_irn" ("irn_paint" olive(m109a1b_irn_g) desert(m109a1b_irn_s) white(m109a1b_irn_w))}
{"irn_paint_m113a_irn" ("irn_paint" olive(m113a_irn_g) desert(m113a_irn_s) white(m113a_irn_w))}
{"irn_paint_m46_irn" ("irn_paint" olive(m46_irn_g) desert(m46_irn_s) white(m46_irn_w))}
{"irn_paint_m60a1_irn" ("irn_paint" olive(m60a1_irn_g) desert(m60a1_irn_s) white(m60a1_irn_w))}
{"irn_paint_raad2_sph_irn" ("irn_paint" olive(raad2_sph_irn_g) desert(raad2_sph_irn_s) white(raad2_sph_irn_w))}
{"irn_paint_safir_dshk_irn" ("irn_paint" olive(safir_dshk_irn_g) desert(safir_dshk_irn_s) white(safir_dshk_irn_w))}
{"irn_paint_samandar_irn" ("irn_paint" olive(samandar_irn_g) desert(samandar_irn_s) white(samandar_irn_w))}
{"irn_paint_shahed238_prr_irn" ("irn_paint" olive(shahed238_prr_irn_g) desert(shahed238_prr_irn_s) white(shahed238_prr_irn_w))}
{"irn_paint_hadid110_irn" ("irn_paint" olive(hadid110_irn_g) desert(hadid110_irn_s) white(hadid110_irn_w))}
{"irn_paint_safir_m40_irn" ("irn_paint" olive(safir_m40_irn_g) desert(safir_m40_irn_s) white(safir_m40_irn_w))}
{"irn_paint_t72m1_iran" ("irn_paint" olive(t72m1_iran_g) desert(t72m1_iran_s) white(t72m1_iran_w))}
{"irn_paint_t72s_irn" ("irn_paint" olive(t72s_irn_g) desert(t72s_irn_s) white(t72s_irn_w))}
{"irn_paint_samavat_irn" ("irn_paint" olive(samavat_irn_g) desert(samavat_irn_s) white(samavat_irn_w))}
{"irn_paint_majid_aras_irn" ("irn_paint" olive(majid_aras_irn_g) desert(majid_aras_irn_s) white(majid_aras_irn_w))}
{"irn_paint_aras3_rezvan_irn" ("irn_paint" olive(aras3_rezvan_irn_g) desert(aras3_rezvan_irn_s) white(aras3_rezvan_irn_w))}
{"irn_paint_tor_m1_irn" ("irn_paint" olive(tor_m1_irn_g) desert(tor_m1_irn_s) white(tor_m1_irn_w))}
{"irn_paint_zulfiqar-3" ("irn_paint" olive(zulfiqar-3_g) desert(zulfiqar-3_s) white(zulfiqar-3_w))}
{"irn_paint_chieftain5p_irn" ("irn_paint" olive(chieftain5p_irn_g) desert(chieftain5p_irn_s) white(chieftain5p_irn_w))}
{"irn_paint_boragh120_irn" ("irn_paint" olive(boragh120_irn_g) desert(boragh120_irn_s) white(boragh120_irn_w))}
{"irn_paint_safir_toophan_irn" ("irn_paint" olive(safir_toophan_irn_g) desert(safir_toophan_irn_s) white(safir_toophan_irn_w))}
{"irn_paint_toofan_mrap_irn" ("irn_paint" olive(toofan_mrap_irn_g) desert(toofan_mrap_irn_s) white(toofan_mrap_irn_w))}
{"irn_paint_khordad3_irn" ("irn_paint" olive(khordad3_irn_g) desert(khordad3_irn_s) white(khordad3_irn_w))}
{"irn_paint_khordad15_irn" ("irn_paint" olive(khordad15_irn_g) desert(khordad15_irn_s) white(khordad15_irn_w))}
{"irn_paint_zelzal2_irn" ("irn_paint" olive(zelzal2_irn_g) desert(zelzal2_irn_s) white(zelzal2_irn_w))}
{"irn_paint_dezful_irn" ("irn_paint" olive(dezful_irn_g) desert(dezful_irn_s) white(dezful_irn_w))}
{"irn_paint_fateh110_irn" ("irn_paint" olive(fateh110_irn_g) desert(fateh110_irn_s) white(fateh110_irn_w))}
{"irn_paint_fath360_irn" ("irn_paint" olive(fath360_irn_g) desert(fath360_irn_s) white(fath360_irn_w))}
{"irn_paint_soumar_irn" ("irn_paint" olive(soumar_irn_g) desert(soumar_irn_s) white(soumar_irn_w))}
{"irn_paint_m107_irn" ("irn_paint" olive(m107_irn_g) desert(m107_irn_s) white(m107_irn_w))}
{"irn_paint_m110_irn" ("irn_paint" olive(m110_irn_g) desert(m110_irn_s) white(m110_irn_w))}
{"irn_paint_mersad_irn" ("irn_paint" olive(mersad_irn_g) desert(mersad_irn_s) white(mersad_irn_w))}
{"irn_paint_kavosh_irn" ("irn_paint" olive(kavosh_irn_g) desert(kavosh_irn_s) white(kavosh_irn_w))}
{"irn_paint_safir74_irn" ("irn_paint" olive(safir74_irn_g) desert(safir74_irn_s) white(safir74_irn_w))}
{"irn_paint_tiam_irn" ("irn_paint" olive(tiam_irn_g) desert(tiam_irn_s) white(tiam_irn_w))}
{"irn_paint_zu23_truck_irn" ("irn_paint" olive(zu23_truck_irn_g) desert(zu23_truck_irn_s) white(zu23_truck_irn_w))}
(include "basij_moto_at_irn.inc")
{"irn_paint_basij_moto_irn"
 {on spawn
  {tags add "irn_paint_pending"}
  {delay 0.4
   {if tagged "irn_snow" {tex_mod "basij_moto_irn_w"}
    else terrain_fx "snow" {tex_mod "basij_moto_irn_w"}
    else tex_mod "winter" "snow" "win" "win1" "win2" "win3" {tex_mod "basij_moto_irn_w"}
    else rand 0.375 {tex_mod "basij_moto_irn_g"}
    else rand 0.6 {tex_mod "basij_moto_irn_s"}
   }
   {tags remove "irn_paint_pending"}
   {tags remove "irn_snow"}
  }
 }
}
