; Common NSO ammunition truck. Include after resupply_generic.inc.
; Mixed national lists overlap. Use each shared group once and add only missing rounds.
(define "nso_supply_items"
	; Infantry, engineers and small UAVs
	("smallarms_rus")
	{item "556Nato ammo" 30 {max 180} {value 1}}
	{item "556NatoS ammo" 30 {max 180} {value 1}}
	{item "556natomb ammo" 100 {max 800} {value 2}}
	{item "762Nato ammo" 100 {max 600} {value 4}}
	{item "12mm_shotgun ammo" 10 {max 50} {value 1}}
	{item "nato_ptr ap ammo" 10 {max 40} {value 1}}
	{item "nato_ptr sn ammo" 10 {max 40} {value 1}}
	{item "103x77_x5 ammo" 10 {max 120} {value 1}}
	("smallarms_nato")
	{item "nato_pg cm ammo" 1 {max 8} {value 1}}
	{item "grenade_xm25 ammo cm" 1 {max 6} {value 1}}
	{item "grenade_xm25 ammo fg" 1 {max 6} {value 1}}
	{item "rq11raven" 1 {max 5} {value 15}}
	{item "40x46ammo 40x46_natopg ammo fg" 1 {max 6} {value 1}}
	{item "smoke grenade rdg2b" 1 {max 3} {value 1}}
	{item "rkg3 grenade" 1 {max 2} {value 1}}
	{item "molotov_coctail grenade" 1 {max 3} {value 1}}
	("mines")
	{item "antipersonnel_claymore mine" 1 {max 3} {value 1}}
	{item "antipersonnel_mon50 mine" 1 {max 3} {value 1}}
	{item "antipersonnel_pob mine" 1 {max 6} {value 1}}
	{item "antitank_tm62m mine" 1 {max 4} {value 1}}
	{item "antitank_tm89 mine" 1 {max 2} {value 1}}
	{item "c4_bomb" 1 {max 2} {value 2}}
	{item "dynamite" 1 {max 2} {value 2}}
	("fpv")
	("UAV_rus")
	{item "molniya1 tm62 ammo" 1 {max 3} {value 50}}
	{item "sting_drone" 1 {max 4} {value 15}}
	{item "nso_baba_82 ammo" 4 {max 4} {value 3}}
	{item "nso_fpv_round ammo" 1 {max 4} {value 15}}

	; Crew-served weapons and vehicle guns
	("hmgun_rus")
	("hmgun_usa")
	("ags30")
	{item "40x53ammo 40x53_usapg ammo cm" 30 {max 250} {value 3}}
	{item "mk19_ammo ammo fg" 30 {max 250} {value 3}}
	("mk19_nato")
	{item "40x53ammo mk19_ammo ammo cm" 30 {max 250} {value 3}}
	("autocannons_rus")
	("autocannons_nato")
	{item "bullet25_USA ap ammo" 10 {max 225} {value 2}}
	{item "bullet25_USA fg ammo" 10 {max 675} {value 2}}
	{item "bullet30_USA cm ammo" 10 {max 400} {value 2}}
	{item "gau-8 ap ammo" 10 {max 300} {value 2}}
	{item "gau-8 fg ammo" 10 {max 600} {value 2}}
	{item "mk30abm apcr_h ammo" 10 {max 200} {value 10}}
	{item "bullet30_RUS_aph ap ammo" 30 {max 170} {value 2}}
	{item "mk30abm_fg mk30abm fg ammo" 10 {max 200} {value 2}}
	("smokes")
	("kaz")
	{item "smoke_shtora ammo" 1 {max 12} {value 1}}
	{item "mortar pdb ammo" 1 {max 5} {value 1}}
	{item "mortar pdd ammo" 1 {max 5} {value 1}}

	; Armour
	("73mm")
	("100mm")
	("100mm_bmp3")
	("100mm_rapira")
	{item "bullet100a_rus_h rok 2a70ammo ammo" 1 {max 8} {value 3}}
	("105mm_usa")
	("105mm_NATO")
	("105mm_idf")
	("105mm_ger")
	("105mm_fr_short")
	("115mm")
	("120mm_UK")
	("120mm_USA")
	{item "bullet120_GER apcr bullet120_NATO bullet120_israel ammo" 1 {max 25} {value 2}}
	{item "bullet120_GER cm bullet120_NATO bullet120_israel ammo" 1 {max 25} {value 2}}
	("120mm_FR")
	{item "bullet125_h_rus rok ammo" 1 {max 6} {value 10}}
	{item "tur_kobra ammo" 1 {max 6} {value 10}}
	{item "tur_kombat ammo" 1 {max 6} {value 10}}
	{item "bullet125_RUS rok ammo" 1 {max 6} {value 10}}
	{item "bullet125_RUS_z apcr ammo" 1 {max 20} {value 2}}
	{item "bullet125_RUS_m apcr ammo" 1 {max 20} {value 2}}
	{item "bullet125_RUS_v apcr ammo" 1 {max 20} {value 2}}
	{item "bullet125_RUS apcr ammo" 1 {max 20} {value 2}}
	{item "bullet125_RUS_s2 apcr ammo" 1 {max 20} {value 2}}
	{item "bullet125_RUS apcr_h ammo" 1 {max 20} {value 2}}
	{item "bullet125_RUS_s1 apcr ammo" 1 {max 20} {value 2}}
	{item "bullet125_RUS_a cm ammo" 1 {max 20} {value 3}}
	{item "bullet125_RUS_b cm ammo" 1 {max 20} {value 3}}
	{item "bullet125_RUS cm ammo" 1 {max 20} {value 3}}
	{item "bullet125_RUS cm_e ammo" 1 {max 10} {value 3}}
	{item "bullet125_RUS fg ammo" 1 {max 25} {value 3}}
	{item "bullet125_RUS_e apcr ammo" 1 {max 20} {value 2}}
	{item "bullet125_RUS_p apcr ammo" 1 {max 20} {value 2}}
	{item "bullet125_RUS_o fg ammo" 1 {max 25} {value 3}}

	; Mortars and guns. The 122, 125 and 152 mm common lists include unavailable variants.
	("mortar_usa")
	("mortar_rus")
	("120mm_NATO_mine")
	("120mm_RUS_mine")
	{item "bullet120_RUS 120mm_nona fg ammo" 1 {max 20} {value 8}}
	{item "bullet120_RUS 120mm_nona rok ammo" 1 {max 10} {value 12}}
	{item "bullet120_RUS 120mm_nona cm ammo" 1 {max 5} {value 3}}
	{item "bullet120_RUS 120mm_nona tb ammo" 1 {max 3} {value 10}}
	{item "bullet122_RUS fg d30ammo ammo" 1 {max 24} {value 10}}
	{item "bullet122_RUS cm d30ammo ammo" 1 {max 5} {value 3}}
	{item "bullet122_RUS sm d30ammo ammo" 1 {max 5} {value 3}}
	{item "bullet122_RUS" "rok" "d30ammo" "ammo" 1 {max 24} {value 15}}
	{item "bullet122_CN" "fg" "d30ammo" "ammo" 1 {max 24} {value 10}}
	{item "bullet122_CN" "rok" "d30ammo" "ammo" 1 {max 2} {value 20}}
	{item "bullet152_RUS rok ammo" 1 {max 20} {value 15}}
	{item "bullet152_RUS fg ammo" 1 {max 40} {value 15}}
	{item "bullet152_RUS_r fg ammo" 1 {max 40} {value 15}}
	{item "3vof34 ammo" 1 {max 20} {value 35}}
	{item "bullet152_RUS_korr2 fg bullet152_RUS ammo" 1 {max 30} {value 15}}
	{item "bullet152_RUS_h fg ammo" 1 {max 20} {value 25}}
	("155mm_USA")
	{item "bullet155_GER fg ammo" 1 {max 40} {value 15}}
	{item "bullet155_GER_r fg ammo" 1 {max 40} {value 15}}
	{item "bullet155_GER_ar fg ammo" 1 {max 20} {value 25}}
	{item "bullet155_NATO fg ammo" 1 {max 30} {value 15}}
	{item "bullet155_NATO_r fg ammo" 1 {max 30} {value 15}}
	{item "bullet155_USA spbe ammo" 1 {max 20} {value 15}}
	{item "bullet152_RUS_a fg bullet152_RUS ammo" 1 {max 40} {value 15}}
	{item "bullet155_fr satt ammo" 1 {max 30} {value 80}}
	("203mm")

	; Rockets and missiles. grad includes the 240 mm Tyulpan round. Only the standard 8F44 for NSO R-17.
	("grad")
	("type63_cn")
	("tochka")
	("atacms")
	("iskander")
	("smerch")
	("lars2")
	("m270")
	("hj400")
	{item "ammo 9m27f" 4 {max 16} {value 90}}
	{item "ammo 140mm_a22 fg" 4 {max 22} {value 30}}
	{item "nso_a200 fg ammo" 8 {max 8} {value 160}}
	{item "ammo r17mp 8f44" 1 {max 2} {value 300}}

	; Reloadable infantry launchers and ATGMs
	("rpg_rus")
	("rpg_usa")
	{item "pzf3 dm22 ammo" 1 {max 1} {value 2}}
	{item "pzf3 dm22i ammo" 1 {max 1} {value 2}}
	{item "pzf3 dm12a1 ammo" 1 {max 2} {value 2}}
	{item "TBG-7V RPG7 ammo" 1 {max 1} {value 2}}
	("atgm_rus")
	{item "tow_missile tow2e ammo" 1 {max 4} {value 10}}
	{item "tow_missile tow2b ammo" 1 {max 2} {value 10}}
	{item "tow_missile tow2_fg ammo" 1 {max 2} {value 15}}
	{item "jav_rock f ammo" 1 {max 2} {value 30}}
	{item "agm-114 k ammo" 4 {max 4} {value 10}}
	{item "spike-er2 spike-er ammo" 1 {max 4} {value 61}}
	{item "hot_rock hot3 ammo" 1 {max 8} {value 10}}
	{item "milan_rock milan-er ammo" 1 {max 4} {value 6}}
	{item "spike-er spike-er ammo" 1 {max 3} {value 65}}
	{item "spike-lr ammo" 1 {max 3} {value 30}}
	{item "eryx_rock ammo" 1 {max 2} {value 3}}
	{item "mmp_missile ammo" 1 {max 2} {value 51}}
	{item "jav_rock ammo" 1 {max 2} {value 30}}
	{item "xmim-115avt1 ammo" 2 {max 10} {value 20}}
	{item "ammo starstreak_ammo" 3 {max 6} {value 30}}
	{item "fagot_concurs 9m111 ammo" 1 {max 5} {value 6}}
	{item "fagot_concurs 9m111m ammo" 1 {max 3} {value 6}}
	{item "fagot_concurs 9m113 ammo" 1 {max 5} {value 10}}

	; Air defence. The 9M333 is already included with atgm_rus.
	{item "9m31 ammo" 1 {max 4} {value 9}}
	{item "9m338 ammo" 4 {max 16} {value 10}}
	{item "9m317 buk ammo" 2 {max 4} {value 25}}
	{item "9m311 ammo" 2 {max 8} {value 25}}
	{item "9m33_rocket ammo" 2 {max 12} {value 9}}
	{item "3m8_krug_rocket ammo" 1 {max 2} {value 35}}
	{item "3m9_kub_rocket ammo" 1 {max 3} {value 25}}
	{item "pantsir 57e6e ammo" 6 {max 12} {value 20}}
	{item "patriot ammo" 2 {max 4} {value 25}}
	{item "tamir ammo" 4 {max 60} {value 15}}
	{item "barak_mrad ammo" 1 {max 8} {value 12}}
	{item "adats ammo" 4 {max 8} {value 50}}
	{item "sampt ammo" 2 {max 8} {value 25}}
	("manpads_rus")
	("manpads_nato")
	{item "fn6a_ammo ammo" 1 {max 4} {value 2}}

	; Aircraft and helicopters
	("c5")
	("c8")
	("c13")
	("hydra")
	("air_stuff_rus")
	("air_stuff_usa")
	{item "trigat ammo" 1 {max 8} {value 10}}
	{item "brimstone ammo" 1 {max 12} {value 60}}
	{item "alarm_missile ammo" 2 {max 4} {value 80}}
	{item "gbu16 ammo" 1 {max 4} {value 30}}
	{item "kleinbombe-44 ammo" 56 {max 112} {value 20}}
	{item "taurus ammo" 1 {max 2} {value 125}}
	{item "storm_shadow ammo" 1 {max 2} {value 125}}
	{item "9m114m shturm cm ammo" 1 {max 4} {value 20}}
)

(define "mp_cwr_nso_heavy"
	{extender "supply_zone"
		{resupply ("nso_supply_items")}
		("irg_heavy_zone_settings")
	}
	("supply_decal")
)
