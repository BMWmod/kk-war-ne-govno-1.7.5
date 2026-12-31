;= HUMAN =====================================

{"tt_tankman"}

{"human"
    ("uncover" u(7))
    ("h_fov" h(70))
    ("v_fov" v(150))
    ("vision_human")
	;{wide 10}
}

{"mp_soldier"
    ("uncover" u(20))
    ("h_fov" h(90))
    ("v_fov" v(150))
    ("vision_human")
	;{wide 10}
}

{"mp_officer"
    ("uncover" u(30))
    ("h_fov" h(100))
    ("v_fov" v(150))
    ("vision_officer")
	;{wide 10}
}
{"mp_elite_officer"
    ("uncover" u(80))
    ("h_fov" h(100))
    ("v_fov" v(150))
    ("vision_elite_officer")
	;{wide 10}
}
{"mp_mgunner"
    ("uncover" u(20))
    ("h_fov" h(90))
    ("v_fov" v(150))
    ("vision_mgunner")
	;{wide 10}
}
{"mp_sniper"
    ("uncover" u(20))
    ("h_fov" h(90))
    ("v_fov" v(150))
    ("vision_sniper")
	;{wide 10}
}

{"mp_specnaz"
    ("uncover" u(20))
    ("h_fov" h(90))
    ("v_fov" v(150))
    ("vision_stealth")
	;{wide 10}
}
{"human_around"
    ("uncover" u(1))
    ("h_fov" h(200))
    ("v_fov" v(150))
    ("human_stand")
}
;========================================
;modern
;radars for 3m2 target
;vision_radar_shipSAM R=4.3*radius
;vision_radar_X_band R=4.3*radius
{"radar_sharp_p37"
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(90))
    ("radius" r(134))	;проверить
    ("vision_radar_L_band")
}
{"radar_llq305a"	;400км
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(90))
    ("radius" r(140))
    ("vision_radar_L_band")
}
{"radarL_hq16"	;HQ-16B СПЦ
    ("uncover" u(1))
    ("h_fov" h(90))
    ("v_fov" v(90))
    ("radius" r(109))
    ("vision_targradar_L_band")
}
{"radar_hawx_anmpq50"	;100km
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(20))
    ("radius" r(114))
    ("vision_radar_L_band")
}
{"radar_hawx_cwar"	;70km
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(20))
    ("radius" r(104))
    ("vision_radar_X_band")
}
{"E2c_radar"
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(90))
    ("radius" r(145))
    ("vision_radar_Hawkeye")
}
{"radarX_buk_85km"	;Бук-М1 СОУ
    ("uncover" u(1))
    ("h_fov" h(60))
    ("v_fov" v(90))
    ("radius" r(110))
    ("vision_radar_shipSAM")
}
{"radarX_buk_120km"	;Бук-М2 СОЦ
    ("uncover" u(1))
    ("h_fov" h(90))
    ("v_fov" v(90))
    ("radius" r(112))
    ("vision_radar_shipSAM")
}
{"radarX_kupol_160km"	;Купол М1-3 СОУ
    ("uncover" u(1))
    ("h_fov" h(30))
    ("v_fov" v(90))
    ("radius" r(115))
    ("vision_radar_shipSAM")
}
{"radarX_around_sampt"	;SAMPT 80 км
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(90))
    ("radius" r(107))
    ("vision_radar_shipSAM")
}
{"radarX_around_elm2084"	;Iron Dome EL/M-2084: as radarX_around_sampt, drones to 470 m
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(90))
    ("radius" r(107))
    ("vision_radar_elm2084")
}
{"radarX_patriot_130km"
    ("uncover" u(1))
    ("h_fov" h(90))
    ("v_fov" v(90))
    ("radius" r(116))
    ("vision_radar_shipSAM")
}
{"Aegis_radar"	;320км
    ("uncover" u(1))
    ("h_fov" h(100))
    ("v_fov" v(100))
    ("radius" r(145))
    ("vision_radar_shipSAM")
}
{"radarX_fort_round"	;rif
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(90))
    ("radius" r(112))
    ("vision_radar_shipSAM")
}
{"radarX_fortm_round"	;320км
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(90))
    ("radius" r(146))
    ("vision_radar_shipSAM")
}
{"Fregat750_radar"	;300км
    ("uncover" u(1))
    ("h_fov" h(100))
    ("v_fov" v(100))
    ("radius" r(115))
    ("vision_radar_shipSAM")
}
{"Fregat710_radar"	;150км
    ("uncover" u(1))
    ("h_fov" h(100))
    ("v_fov" v(100))
    ("radius" r(113))
    ("vision_radar_shipSAM")
}
{"aircraft_radarX_350km"
    ("uncover" u(1))
    ("h_fov" h(120))
    ("v_fov" v(120))
    ("radius" r(115))
    ("vision_radar_X_band")
}
{"aircraft_radarX_200km"
    ("uncover" u(1))
    ("h_fov" h(120))
    ("v_fov" v(120))
    ("radius" r(88))
    ("vision_radar_X_band")
}
{"aircraft_radarX_185km"	;wide FOV - CAPTOR radar for EF2000
    ("uncover" u(1))
    ("h_fov" h(180))
    ("v_fov" v(180))
    ("radius" r(84))
    ("vision_radar_X_band")
}
{"aircraft_radarX_150km"
    ("uncover" u(1))
    ("h_fov" h(120))
    ("v_fov" v(120))
    ("radius" r(74))
    ("vision_radar_X_band")
}
{"aircraft_radarX_130km"
    ("uncover" u(1))
    ("h_fov" h(120))
    ("v_fov" v(120))
    ("radius" r(71))
    ("vision_radar_X_band")
}
{"aircraft_radarX_100km"
    ("uncover" u(1))
    ("h_fov" h(120))
    ("v_fov" v(120))
    ("radius" r(66))
    ("vision_radar_X_band")
}
{"aircraft_radarX_80km"
    ("uncover" u(1))
    ("h_fov" h(120))
    ("v_fov" v(120))
    ("radius" r(53))
    ("vision_radar_X_band")
}
{"aircraft_radarX_60km"
    ("uncover" u(1))
    ("h_fov" h(120))
    ("v_fov" v(120))
    ("radius" r(41))
    ("vision_radar_X_band")
}
{"aircraft_radarL_150km"
    ("uncover" u(1))
    ("h_fov" h(210))
    ("v_fov" v(90))
    ("radius" r(129))
    ("vision_radar_L_band")
}
{"aircraft_radar_X_side"	;better on ground targets, but small
    ("uncover" u(1))
    ("h_fov" h(90))
    ("v_fov" v(90))
    ("radius" r(41))
    ("vision_radar_X_band_small")
}
{"radar_pnsr5"
    ("uncover" u(100))
    ("h_fov" h(108))
    ("v_fov" v(90))
    ("radius" r(130))
    ("vision_radar_doppler_gr")
}
{"radar_bs903"
    ("uncover" u(100))
    ("h_fov" h(108))
    ("v_fov" v(90))
    ("radius" r(160))
    ("vision_radar_doppler_gr")
}
{"radar_pnsr5m"
    ("uncover" u(100))
    ("h_fov" h(108))
    ("v_fov" v(90))
    ("radius" r(220))
    ("vision_radar_doppler_gr")
}
{"radar_90grad"		;Mi-28, Apache, approx 15 km
    ("uncover" u(1))
    ("h_fov" h(90))
    ("v_fov" v(90))
    ("vision_radar_ground")
}
{"radar_wide"	;m163 7km
    ("uncover" u(1))
    ("h_fov" h(150))
    ("v_fov" v(150))
    ("radius" r(41))
    ("vision_radar_short")
}
{"radar_around_apache"	;Apache, approx 15 km
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("vision_radar_air")
}
{"radar_air_mi28n"	;Mi-28, approx 15 km
    ("uncover" u(1))
    ("h_fov" h(180))
    ("v_fov" v(60))
    ("vision_radar_air")
}
{"pelengator_strela10"	;182м по самолету
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(180))
	("radius" r(42.3))
    ("vision_pelengator")	;видит авиацию и РЛС ПВО, не видит ракеты и наземные цели
}
{"pelengator_strela10_side"	;182м по самолету
    ("uncover" u(1))
    ("h_fov" h(90))
    ("v_fov" v(180))
	("radius" r(42.3))
    ("vision_pelengator")	;видит авиацию и РЛС ПВО, не видит ракеты и наземные цели
}
{"radar_around"	;16km, Тунгуска, Шилка, т.п.
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("radius" r(54))
    ("vision_radar_short")
}
{"sting_seeker"	; nose camera of the Sting interceptor: only what flies, 120 .. 140 m ahead
    ("uncover" u(5))
    ("h_fov" h(110))
    ("v_fov" v(150))
    ("radius" r(40))
    {rules
        ("human_invisible")
        ("ground_veh_invisible")
        ("proj_point_invisible")
        {small_UAV 3 {still 3}} {hadid110_irn 2.4 {still 2.4}} {drone_UAV 2 {still 2}} {UAV 3.2 {still 3.2}}
        {plane 3.5 {still 2}} {helicopter 3.5 {still 3}} {stealth_plane 2 {still 1}}
        {missile 0.001} {impactor 0.001} {targetable_missile 0.001} {targetable_impactor 0.001} {glide_bomb 0.001}
        {bigship 0.001} {submarine 0.001}
    }
    {mods {stand 1}}
}
{"radar_around_skynex"	; Skynex: radar_around + FPV drones (class drone_UAV) 3x farther (~160 m instead of 54, gun range 150)
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("radius" r(54))
    {rules
        ("human_invisible")
        ("cannon_in_rad_spectre" radar(1) stand_radar(1))
        ("ground_veh_in_rad_spectre" radar(1) stand_radar(1))
        ("stealth_plane_in_rad_spectre_short" radar(1) stand_radar(1))
        ("small_UAV_in_rad_spectre" radar(1) stand_radar(1))
        ("aviation_in_rad_spectre" radar(1) stand_radar(1))
        ("marine_in_rad_spectre" radar(1) stand_radar(1))
        {missile 0.001} {targetable_missile 5}
		{impactor 0.001} {targetable_impactor 5.5} {glide_bomb 5.5}
        {proj_point 0.001}
		{antirad_point 0.001}
		{large_antirad_point 0.001}
        {drone_UAV 3 {still 3}}
    }
    {mods {stand 1}}
}
{"radar_around_roland"	;25km
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("radius" r(75))
    ("vision_radar_short")
}
{"radar_around_shorad"	;30km
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("radius" r(76))
    ("vision_radar_short")
}
{"radar_around_podkat"	; 35km
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("radius" r(86))
    ("vision_radar_short")
}
{"radar_pantsir_s"	; 35km Панцирь-С (1 полотно малый 1РС1-1Е)
    ("uncover" u(1))
    ("h_fov" h(90))
    ("v_fov" v(180))
    ("radius" r(86))
    ("vision_radar_shipSAM")
}
{"radar_pantsir_s1"	; 52km Панцирь-С (1 полотно малый 1РС1-1Е)
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("radius" r(98))
    ("vision_radar_shipSAM")
}
{"radar_pantsir_s_front"	; 30km Панцирь-С (станция подсвета 1РС2-1Е) малый сектор
    ("uncover" u(1))
    ("h_fov" h(25))
    ("v_fov" v(180))
    ("radius" r(81))
    ("vision_radar_short")
}
{"radar_sharp_hq7b"	; 40km малый сектор
    ("uncover" u(1))
    ("h_fov" h(25))
    ("v_fov" v(45))
    ("radius" r(93))
    ("vision_radar_short")
}
{"radar_around_long"	;310m ovod and Zubr all-around radar
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("radius" r(150))
    ("vision_radar")
}
;-----------------------------------------------------

{"shtora_visor"
    ("uncover" u(10))
    ("h_fov" h(360))
    ("v_fov" v(90))
    ("radius" r(100))
    ("vision_shtora")
}
{"shtora90_visor"
    ("uncover" u(10))
    ("h_fov" h(100))
    ("v_fov" v(120))
    ("radius" r(100))
    ("vision_shtora")
}
{"trophy_visor"
    ("uncover" u(20))
    ("h_fov" h(110))
    ("v_fov" v(60))
    ("radius" r(100))
    ("vision_shtora")
}
;-----------------------------------------------------
{"tank_gunner_optic_1g"
    ("uncover" u(5))
    ("h_fov" h(15))
    ("v_fov" v(140))
    ("vision_optic_modern_1gen_ground")
	;{wide 10}
}
{"tank_gunner_optic_2g"
    ("uncover" u(5))
    ("h_fov" h(15))
    ("v_fov" v(140))
    ("vision_optic_modern_2gen_ground")
	;{wide 10}
}
{"tank_gunner_optic_3g"
    ("uncover" u(5))
    ("h_fov" h(15))
    ("v_fov" v(140))
    ("vision_optic_modern_3gen_ground")
	;{wide 10}
}
{"tank_gunner_optic_IR_1g"
    ("uncover" u(25))
    ("h_fov" h(15))
    ("v_fov" v(140))
    ("vision_optic_modern_and_IR_1gen_ground")
	;{wide 10}
}
{"tank_gunner_optic_IR_2g"
    ("uncover" u(35))
    ("h_fov" h(15))
    ("v_fov" v(140))
    ("vision_optic_modern_and_IR_2gen_ground")
	;{wide 10}
}
{"tank_gunner_optic_IR_3g"
    ("uncover" u(35))
    ("h_fov" h(15))
    ("v_fov" v(140))
    ("vision_optic_modern_and_IR_3gen_ground")
	;{wide 10}
}
{"tank_gunner_optic_IR_4g"
    ("uncover" u(35))
    ("h_fov" h(15))
    ("v_fov" v(140))
    ("vision_optic_modern_and_IR_4gen_ground")
	;{wide 10}
}
{"aircraft_optic_2g"
    ("uncover" u(35))
    ("h_fov" h(35))
    ("v_fov" v(140))
    ("vision_optic_modern_2gen")
}
{"aircraft_optic_3g"
    ("uncover" u(35))
    ("h_fov" h(35))
    ("v_fov" v(140))
    ("vision_optic_modern_3gen")
}
{"aircraft_optic_3g_wide"
    ("uncover" u(35))
    ("h_fov" h(120))
    ("v_fov" v(180))
    ("vision_optic_modern_3gen")
}
{"aircraft_optic_3g_360"
    ("uncover" u(35))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("vision_optic_modern_3gen")
}
{"aircraft_optic_IR_1g"
    ("uncover" u(35))
    ("h_fov" h(35))
    ("v_fov" v(140))
    ("vision_optic_modern_and_IR_1gen")
}
{"aircraft_optic_IR_2g"
    ("uncover" u(35))
    ("h_fov" h(35))
    ("v_fov" v(180))
    ("vision_optic_modern_and_IR_2gen")
}
{"aircraft_optic_IR_2g_wide"
    ("uncover" u(35))
    ("h_fov" h(120))
    ("v_fov" v(180))
    ("vision_optic_modern_and_IR_2gen")
}
{"aircraft_optic_IR_3g"
    ("uncover" u(35))
    ("h_fov" h(35))
    ("v_fov" v(180))
    ("vision_optic_modern_and_IR_3gen")
}
{"aircraft_optic_IR_3g_wide"
    ("uncover" u(35))
    ("h_fov" h(120))
    ("v_fov" v(180))
    ("vision_optic_modern_and_IR_3gen")
}
{"aircraft_optic_IR_4g"
    ("uncover" u(35))
    ("h_fov" h(180))
    ("v_fov" v(180))
    ("vision_optic_modern_and_IR_4gen")
}
{"aircraft_optic_IR_4g_platan"
    ("uncover" u(35))
    ("h_fov" h(70))
    ("v_fov" v(180))
    ("vision_optic_modern_and_IR_4gen")
}
{"uav_optic_optic_IR_1g"
    ("uncover" u(5))
    ("h_fov" h(1))
    ("v_fov" v(45))
    ("vision_optic_modern_and_IR_1gen_ground")
	;{wide 10}
}
;-------------------------------------------
{"missile"
;    ("radius" r(315))
    ("radius" r(415))
    ("uncover" u(350))
    ("h_fov" h(90))
    ("v_fov" v(90))
    ("vision_missile")
}
{"antimissile"
;    ("radius" r(315))
    ("radius" r(415))
    ("uncover" u(350))
    ("h_fov" h(90))
    ("v_fov" v(90))
    ("vision_antimissile")
}
{"semiLR_missile"
    ("radius" r(550))
    ("uncover" u(350))
    ("h_fov" h(70))
    ("v_fov" v(70))
    ("vision_missile")
}
{"vertical_missile"
    ("radius" r(315))
    ("uncover" u(350))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("vision_missile")
}
{"LRmissile"	;perhaps dont work
    ("radius" r(690))
    ("uncover" u(420))
;    ("radius" r(520))
;    ("uncover" u(120))
    ("h_fov" h(90))
    ("v_fov" v(90))
    ("vision_missile")
}
;Storm Shadow: sees its GPS marker only within 300 m (in any direction) -> flies level, then dives
{"storm_shadow_missile"
    ("radius" r(300))
    ("uncover" u(300))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("vision_missile")
}
; Only the last part of the flight tracks the dispersed ground point.
{"arash2_terminal"
    ("radius" r(250))
    ("uncover" u(350))
    ("h_fov" h(180))
    ("v_fov" v(180))
    {rules
        ("human_invisible")
        ("ground_veh_invisible")
        ("aviation_invisible")
        {missile 0.001} {targetable_missile 0.001}
        {impactor 0.001} {targetable_impactor 0.001}
        {bigship 0.001} {submarine 0.001}
        {proj_point 5}
        {antirad_point 0.001} {large_antirad_point 0.001}
    }
    {mods {stand 1}}
}
{"qader_terminal"
    ("radius" r(225))
    ("uncover" u(225))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("vision_missile")
}
{"bullseye_gps"	;Bullseye cruises level until the final approach.
	("radius" r(185))
	("uncover" u(185))
	("h_fov" h(360))
	("v_fov" v(180))
	("vision_missile")
}
{"soumar_terminal"
    ("radius" r(225))
    ("uncover" u(225))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("vision_missile")
}
{"s2_sopka_terminal"
    ("radius" r(175))
    ("uncover" u(175))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("vision_missile")
}
{"vertical_LRmissile"
    ("radius" r(690))
    ("uncover" u(420))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("vision_missile")
}
{"vertical_antimissile"
    ("radius" r(690))
    ("uncover" u(350))
    ("h_fov" h(90))
    ("v_fov" v(90))
    ("vision_antimissile")
}
{"vertical_antimissile_side"
    ("radius" r(690))
;    ("radius" r(420))
;    ("uncover" u(350))
    ("uncover" u(10))
    ("h_fov" h(360))
;    ("v_fov" v(360))
    ("v_fov" v(60))
   ("vision_antimissile")
}
{"torpedo_small"
;    ("radius" r(113))
    ("radius" r(150))
    ("uncover" u(180))
    ("h_fov" h(360))
    ("v_fov" v(180))
    ("vision_missile")
}
{"missile_sam"
;    ("radius" r(113))
    ("radius" r(250))
    ("uncover" u(350))
    ("h_fov" h(180))
    ("v_fov" v(180))
    ("vision_missile")
}
{"antimissile_sam"
;    ("radius" r(113))
    ("radius" r(250))
    ("uncover" u(350))
    ("h_fov" h(180))
    ("v_fov" v(180))
    ("vision_antimissile")
}
{"missile_close"
    ("radius" r(58))
    ("uncover" u(350))
    ("h_fov" h(240))
    ("v_fov" v(240))
    ("vision_missile")
}
{"antimissile_close"
    ("radius" r(38))
    ("uncover" u(350))
    ("h_fov" h(240))
    ("v_fov" v(240))
    ("vision_antimissile")
}
{"harm_passive_radar"
    ("radius" r(350))
    ("uncover" u(350))
    ("h_fov" h(120))
    ("v_fov" v(120))
    ("vision_antirad")
}
{"kilshon_seeker"	;AGM-45 Shrike of the Kilshon: harm_passive_radar, but only 10 degrees to each side: it goes for the radar it was launched at
    ("radius" r(350))
    ("uncover" u(350))
    ("h_fov" h(20))
    ("v_fov" v(120))
    ("vision_antirad")
}
{"antiship_missile"
    ("radius" r(250))
    ("uncover" u(10))
    ("h_fov" h(90))
    ("v_fov" v(150))
    ("vision_antiship_missile")
}
{"antiship_missile_close"
    ("radius" r(20))
    ("uncover" u(10))
    ("h_fov" h(180))
    ("v_fov" v(60))
    ("vision_antiship_missile")
}
{"largeantiship_missile"
    ("radius" r(750))
    ("uncover" u(10))
    ("h_fov" h(60))
    ("v_fov" v(150))
    ("vision_largeantiship_missile")
}
{"largeantiship_missile_close"
    ("radius" r(70))
    ("uncover" u(10))
    ("h_fov" h(80))
    ("v_fov" v(30))
    ("vision_largeantiship_missile")
}
{"none"}








;= SPECIAL ===================================

{"soldier_focused"
    ("uncover" u(10))
    ("h_fov" h(20))
    ("v_fov" v(50))
;    ("vision_human")
    ("vision_binocular")
}

{"rifle_telescope"
    ("uncover" u(7))
    ("h_fov" h(360))
    ("v_fov" v(120))
    ("glass" args 7)
}

{"field_glass"
    ("uncover" u(7))
    ("h_fov" h(45))
    ("v_fov" v(120))
    ("glass" args 50)
}

{"sam_no_radar_datalink"
    ("h_fov" h(360))
    ("v_fov" v(180))
	("datalink" r(260))
}	

{"uav_detector"
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(180))
	("radius" r(42.3))
    ("vision_uav_detector")
}
;= CANNON ========================================

{"cannon_main"
    ("uncover" u(5))
    ("h_fov" h(60))
    ("v_fov" v(140))
    ("vision_optic")
}

{"cannon_mgun"
    ("uncover" u(5))
    ("h_fov" h(50))
    ("v_fov" v(140))
    ("vision_human")
;    {wide 2}
}

{"cannon_main-far"
    ("uncover" u(5))
    ("h_fov" h(60))
    ("v_fov" v(140))
    ("vision_optic")
}

{"cannon_crew"
    ("uncover" u(5))
    ("h_fov" h(50))
    ("v_fov" v(140))
    ("human_stand")
	;{wide 10}
}

;= VEHICLE & MOTO ============================

{"vehicle_main"
    ("uncover" u(5))
    ("h_fov" h(50))
    ("v_fov" v(140))
    ("vision_driver")
}

{"vehicle_main_IR"
    ("uncover" u(25))
    ("h_fov" h(50))
    ("v_fov" v(140))
    ("vision_driver_IR")
}

{"vehicle_main_180"
    ("uncover" u(25))
    ("h_fov" h(180))
    ("v_fov" v(140))
    ("vision_driver")
}

{"vehicle_main_IR_360"
    ("uncover" u(25))
    ("h_fov" h(360))
    ("v_fov" v(140))
    ("vision_driver_IR")
}

{"vehicle_top_mgun"
    ("uncover" u(5))	;without it the own crew, hatches and shields next to the eye block the whole view
    ("h_fov" h(90))
    ("v_fov" v(140))
    ("vision_human")
}
{"vehicle_top_turret2"
    ("uncover" u(3))
    ("h_fov" h(100))
    ("v_fov" v(20))
    ("vision_turret")
}
{"vehicle_top_turret"
    ("uncover" u(1))
    ("h_fov" h(360))
    ("v_fov" v(20))
    ("vision_turret")
}
{"moto"
    ("uncover" u(5))
    ("h_fov" h(30))
    ("v_fov" v(140))
    ("vision_driver")
}
{"moto_crew"
    ("uncover" u(5))
    ("h_fov" h(90))
    ("v_fov" v(60))
    ("vision_driver")
}

{"moto_around"
    ("uncover" u(3))
    ("h_fov" h(120))
    ("v_fov" v(60))
    ("driver_stand")
}

;= TANK ======================================
{"mg_hull"
    ("uncover" u(3))
    ("h_fov" h(5))
    ("v_fov" v(90))
    ("vision_tgunner")
}
{"tank_main-l"
    ("uncover" u(5))
    ("h_fov" h(30))
    ("v_fov" v(140))
    ("vision_driver")
}

{"tank_main-m"
    ("uncover" u(5))
    ("h_fov" h(25))
    ("v_fov" v(140))
    ("vision_driver")
}

{"tank_main-h"
    ("uncover" u(5))
    ("h_fov" h(25))
    ("v_fov" v(140))
    ("vision_driver")
}

{"tank_driver"
    ("uncover" u(3))
    ("h_fov" h(50))
    ("v_fov" v(20))
    ("vision_driver")
}

{"tank_back"
    ("uncover" u(3))
    ("h_fov" h(50))
    ("v_fov" v(120))
    ("vision_driver")
}
{"l_tank_unc"
    ("uncover" u(70))
    ("h_fov" h(25))
    ("v_fov" v(180))
    ("vision_optic_unc")
}
{"tank_around-l"

}

{"tank_around-m"

}

{"tank_around-h"

}

;===================
{"Visor_Artil"
    ("uncover" u(3))
    ("h_fov" h(15))
    ("v_fov" v(100))
    ("vision_optic")
}

{"Visor_BTR"
    ("uncover" u(10))
    ("h_fov" h(30))
    ("v_fov" v(100))
    ("vision_driver")
}


{"Visor_CAY"
    ("uncover" u(5))
    ("h_fov" h(25))
    ("v_fov" v(180))
    ("vision_optic")
}

{"sau_unc" 
    ("uncover" u(70))
    ("h_fov" h(25))
    ("v_fov" v(180))
    ("vision_optic_unc")
}

{"Visor_Tank_Long"
    ("uncover" u(5))
    ("h_fov" h(25))
    ("v_fov" v(180))
    ("vision_driver")
}

{"Visor_Tank"
    ("uncover" u(5))
    ("h_fov" h(25))
    ("v_fov" v(180))
    ("vision_optic_driver")
}

{"tank_unc"
    ("uncover" u(70))
    ("h_fov" h(25))
    ("v_fov" v(180))
    ("vision_optic_unc")
}

{"Visor_cannon"
    ("uncover" u(5))
    ("h_fov" h(25))
    ("v_fov" v(180))
    ("vision_optic")
}
{"cann_unc"
    ("uncover" u(70))
    ("vision_optic_unc")
}

{"gunfire_detector"	;detects shooting targets - 2km for smallarms
					;does not detect movement sound, only supersonic shockwaves
	{radius 100}
	{h_fov 360}
   	{v_fov 180}
	{uncover 100}
    ("sensor_acoustic")
}

{"sonar_ship_50km"	;detects submarines and ships only
	{radius 300}	;50km moving sub, 25km static sub, 220 ship
	{h_fov 360}
   	{v_fov 45}
	{uncover 10}
    ("sensor_ship_sonar")
}
{"sonar_ship_15km"	;detects submarines and ships only
	{radius 220}	
	{h_fov 360}
   	{v_fov 45}
	{uncover 10}
    ("sensor_ship_sonar")
}
{"sonar_torpedo"	;detects submarines and ships only
	{radius 200}	
	{h_fov 60}
   	{v_fov 45}
	{uncover 10}
    ("sensor_ship_sonar")
}

; Iranian UAVs
{"irn_uav_crew"
    {radius 30} {uncover 5} {h_fov 70} {v_fov 150}
    {rules
        ("vision_new_optic_human_cannon")
        ("vision_new_optic_vehicle")
    }
    {mods {stand 1}}
}
{"irn_uav_near"
    {radius 50} {uncover 5} {h_fov 360} {v_fov 180}
    {rules
        ("vision_new_optic_human_cannon")
        ("vision_new_optic_vehicle")
    }
    {mods {stand 1}}
}
{"irn_uav_ababil"
    {radius 72} {uncover 5} {h_fov 180} {v_fov 180}
    {rules
        ("vision_new_optic_IR_human_cannon")
        ("vision_new_optic_IR_vehicle")
    }
    {mods {stand 1}}
}
{"irn_uav_karrar"
    {radius 35} {uncover 5} {h_fov 120} {v_fov 180}
    {rules
        ("vision_new_optic_IR_human_cannon")
        ("vision_new_optic_IR_vehicle")
    }
    {mods {stand 1}}
}
{"irn_uav_mohajer"
    {radius 98} {uncover 5} {h_fov 180} {v_fov 180}
    {rules
        ("vision_new_optic_IR_human_cannon")
        ("vision_new_optic_IR_vehicle")
    }
    {mods {stand 1}}
}
{"irn_uav_shahed"
    {radius 80} {uncover 5} {h_fov 180} {v_fov 180}
    {rules
        ("vision_new_optic_IR_human_cannon")
        ("vision_new_optic_IR_vehicle")
    }
    {mods {stand 1}}
}
{"irn_uav_ababil_t"
    {radius 45} {uncover 5} {h_fov 120} {v_fov 180}
    {rules
        ("vision_new_optic_IR_human_cannon")
        ("vision_new_optic_IR_vehicle")
    }
    {mods {stand 1}}
}
{"irn_uav_meraj"
    {radius 35} {uncover 5} {h_fov 1} {v_fov 45}
    {rules
        ("vision_new_optic_IR_human_cannon")
        ("vision_new_optic_IR_vehicle")
    }
    {mods {stand 1}}
}

; NSO pickup. The driver's ordinary ground vision is separate.
(include "cage_visions.inc")
{"nso_drone_watch"
    {radius 60} {uncover 5} {h_fov 360} {v_fov 180}
    {rules
        ("human_invisible")
        ("ground_veh_invisible")
        ("proj_point_invisible")
        ("missile_visible")
        {glide_bomb 0.001} {bigship 0.001} {submarine 0.001}
        {stealth_plane 0.001} {plane 0.001} {helicopter 0.001} {UAV 0.001}
        {drone_UAV 3 {still 3}}
        {small_UAV 3 {still 3}}
        {hadid110_irn 2.1 {still 1.12}}
    }
    {mods {stand 1}}
}
