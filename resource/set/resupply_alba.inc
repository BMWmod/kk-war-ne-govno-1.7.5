; Include after resupply_generic.inc. Keep the local depots separate from vehicle ammunition.
(define "alba_small_arms"
    {item "762 ammo" 30 {max 180} {value 1}}
    {item "rpk_ammo ammo" 45 {max 180} {value 1}}
    {item "pkm_ammo ammo" 100 {max 600} {value 4}}
    {item "svd_ammo ammo" 10 {max 120} {value 1}}
    {item "556nato ammo" 30 {max 180} {value 1}}
    {item "762nato ammo" 100 {max 600} {value 4}}
)

(define "alba_infantry_supply"
    ("alba_small_arms")
    {item "f1 grenade" 1 {max 4} {value 1}}
    {item "smoke grenade rdg2b" 1 {max 3} {value 1}}
    {item "pg-7vl rpg7 ammo" 1 {max 3} {value 1}}
)

; Four ground brigades have 400 points each. Support flags retain the standard 300.
(define "land_troops_flag_alba"
    {extender "supply_zone"
        {resupply ("alba_infantry_supply")}
        {radius 10}
        {resupplyPeriod 5}
        {regenerationPeriod 1.2}
        {limit %stock}
    }
    ("supply_decal")
)

; The reinforced BPD workshop carries rifle ammunition as well as repair tools.
(define "mp_cwr_alba_bpd"
    {extender "supply_zone"
        {resupply ("alba_small_arms")}
        {radius 10}
        {resupplyPeriod 5}
        {regenerationPeriod 4.4}
        {limit 100}
    }
    ("supply_decal")
)

(define "alba_aa_guns"
    {item "bullet23 bzt zenite ammo" 10 {max 400} {value 2}}
    {item "bullet23 ofzt zenite ammo" 10 {max 400} {value 2}}
    {item "bullet37 zenite ammo" 5 {max 205} {value 2}}
)

(define "alba_mortars"
    ("mortar_rus")
    {item "bullet120_rus_mine bullet120_2b11_mine fg ammo" 2 {max 30} {value 5}}
    {item "bullet120_rus_mine bullet120_2b11_mine sm ammo" 1 {max 6} {value 3}}
    {item "bullet120_cn 120mm_nona fg ammo" 1 {max 20} {value 6}}
    {item "bullet120_cn 120mm_nona cl ammo" 1 {max 10} {value 8}}
    {item "bullet120_cn 120mm_nona rok ammo" 1 {max 5} {value 15}}
)

(define "mp_cwr_alba_common"
    {extender "supply_zone"
        {resupply
            ("alba_infantry_supply")
            {item "bandage" 1 {max 5} {value 1}}
            {item "alba_mambi ammo" 5 {max 30} {value 2}}
            {item "rpg7_og-7v rpg7 ammo" 1 {max 4} {value 2}}
            ("hmgun_rus")
            {item "osv_fg ammo" 5 {max 15} {value 1}}
            ("alba_aa_guns")
            ("alba_mortars")
            ("type63_cn")
            ("73mm")
            ("100mm")
            ("100mm_rapira")
            ("100mm_bmp3")
            ("105mm_cn")
            ("115mm")
            ("smokes")
            {item "bullet25_USA ap ammo" 10 {max 225} {value 2}}
            {item "bullet25_USA fg ammo" 10 {max 675} {value 2}}
            {item "bullet30_RUS_aph ap ammo" 30 {max 170} {value 2}}
            {item "bullet30_RUS fg ammo" 30 {max 350} {value 2}}
            {item "bullet30_RUS apcr_cn ap ammo" 30 {max 170} {value 3}}
            {item "bullet30_RUS fg_cn fg ammo" 30 {max 350} {value 2}}
            {item "bullet90_fr cm bullet90_nato ammo" 1 {max 19} {value 4}}
            {item "bullet_tosan_irn fg bullet90_nato ammo" 1 {max 24} {value 4}}
            {item "bullet100a_rus_h rok 2a70ammo ammo" 1 {max 8} {value 3}}
            {item "bullet125_rus_z apcr ammo" 1 {max 20} {value 2}}
            {item "bullet125_rus_m apcr ammo" 1 {max 20} {value 2}}
            {item "bullet125_rus_a cm ammo" 1 {max 20} {value 3}}
            {item "bullet125_rus_b cm ammo" 1 {max 20} {value 3}}
            {item "bullet125_rus fg ammo" 1 {max 25} {value 3}}
            {item "bullet125_rus_o fg ammo" 1 {max 22} {value 3}}
            {item "9k14m ammo" 1 {max 4} {value 4}}
            {item "fagot_concurs 9m113m1 ammo" 1 {max 5} {value 10}}
            {item "tow_missile tow2e ammo" 1 {max 4} {value 10}}
            {item "tow_missile tow2b ammo" 1 {max 2} {value 10}}
            {item "tow_missile tow2_fg ammo" 1 {max 2} {value 15}}
            {item "igla_s ammo" 1 {max 2} {value 2}}
        }
        {radius 10}
        {resupplyPeriod 5}
        {regenerationPeriod 4.4}
        {limit 200}
    }
    ("supply_decal")
)

; Frontera and Rubezh draw their reserve rounds from the artillery truck.
(define "mp_cwr_alba_art"
    {extender "supply_zone"
        {resupply
            ("alba_mortars")
            ("type63_cn")
            ("100mm")
            ("100mm_rapira")
            {item "bullet122_RUS fg d30ammo ammo" 1 {max 24} {value 10}}
            {item "bullet122_RUS rok d30ammo ammo" 1 {max 17} {value 15}}
            {item "bullet122_RUS cm d30ammo ammo" 1 {max 5} {value 3}}
            {item "bullet122_RUS sm d30ammo ammo" 1 {max 5} {value 3}}
            {item "bullet130_RUS fg ammo" 1 {max 15} {value 15}}
            {item "bullet152_RUS_a fg bullet152_RUS ammo" 1 {max 25} {value 15}}
            {item "bullet152_RUS rok ammo" 1 {max 10} {value 15}}
            {item "c5 fg ammo" 8 {max 64} {value 14}}
            {item "grad rok ammo" 8 {max 40} {value 100}}
            {item "212mm_rbu ammo" 2 {max 12} {value 70}}
            {item "alba_p15m_round ammo" 1 {max 2} {value 200}}
        }
        {radius 10}
        {resupplyPeriod 8}
        {regenerationPeriod 2.4}
        {limit 500}
    }
    ("supply_decal")
)

(define "alba_interceptors"
    {item "bullet23_115 bzt zenite ammo" 10 {max 200} {value 3}}
    {item "bullet23_115 ofzt zenite ammo" 10 {max 500} {value 3}}
    {item "GSH-30_ammo ap ammo" 10 {max 150} {value 2}}
    {item "r-3c ammo" 1 {max 2} {value 5}}
    {item "r60_su25 ammo" 1 {max 4} {value 5}}
    {item "r_27er ammo" 1 {max 2} {value 5}}
    {item "r-73 ammo" 1 {max 4} {value 5}}
)

(define "mp_cwr_alba_pvo"
    {extender "supply_zone"
        {resupply
            ("alba_aa_guns")
            ("alba_interceptors")
            {item "igla_s ammo" 1 {max 2} {value 2}}
            {item "strela10 9m333 ammo" 2 {max 8} {value 9}}
            {item "9m33_rocket ammo" 2 {max 12} {value 9}}
            {item "3m9_kub_rocket ammo" 1 {max 3} {value 25}}
            {item "9m317 buk ammo" 2 {max 4} {value 25}}
            {item "3m8_krug_rocket ammo" 1 {max 2} {value 35}}
        }
        {radius 10}
        {resupplyPeriod 8}
        {regenerationPeriod 2.4}
        {limit 500}
    }
    ("supply_decal")
)

(define "mp_cwr_alba_avia"
    {extender "supply_zone"
        {resupply
            ("alba_interceptors")
            {item "alba_eleron3sv ammo" 1 {max 5} {value 15}}
            {item "alba_shahed_rail base ammo" 1 {max 2} {value 70}}
            {item "pkm_ammo ammo" 100 {max 600} {value 4}}
            {item "Hcb_ammo ammo" 50 {max 450} {value 1}}
            {item "M61ammo vulcan20mm ammo" 20 {max 500} {value 2}}
            {item "C5 fg ammo" 8 {max 128} {value 6}}
            {item "C5 cm ammo" 8 {max 64} {value 6}}
            {item "C5 cm_e ammo" 8 {max 64} {value 6}}
            ("c8")
            {item "9m114m shturm cm ammo" 1 {max 4} {value 20}}
            {item "ababil3_aa_irn_qaem ammo" 1 {max 2} {value 9}}
            {item "fab_250 ammo" 1 {max 4} {value 10}}
            {item "gbu10 ammo" 1 {max 2} {value 30}}
            {item "aim-9l_ammo ammo" 2 {max 2} {value 5}}
            {item "agm-65D ammo" 1 {max 2} {value 22}}
            {item "x31p ammo" 2 {max 4} {value 90}}
            {item "x59m ammo" 1 {max 2} {value 125}}
        }
        {radius 20}
        {resupplyPeriod 5}
        {regenerationPeriod 2.4}
        {limit 900}
    }
    ("supply_decal")
)
