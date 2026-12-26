; NSO supply. Retain the support vehicles' original limits and intervals.
; The inherited 122/125/152 lists refer to three shell types absent from Cold War.
(define "nso_ground_items"
	("fpv")
	("smallarms_rus")
	("smallarms_west")
	("smallarms_usa")
	("smallarms_nato")
	("hmgun_rus")
	("hmgun_usa")
	("hmgun_nato")
	("ags30")
	("mk19_usa")
	("mk19_nato")
	("mortar_usa")
	("mortar_rus")
	("UAV_rus")
	("UAV_molniya")
	("autocannons_rus")
	("autocannons_usa")
	("autocannons_nato")
	("hydra")
	("73mm")
	("c5")
	("c8")
	("c13")
	("100mm")
	("100mm_bmp3")
	("100mm_rapira")
	("105mm_usa")
	("105mm_NATO")
	("105mm_idf")
	("105mm_ger")
	("105mm_fr_short")
	("115mm")
	("120mm_UK")
	("120mm_USA")
	("120mm_GER")
	("120mm_FR")
	("120mm_IDF")
	("120mm_NATO_mine")
	("120mm_RUS_mine")
	("155mm_USA")
	("155mm_NATO")
	("smokes")
	("kaz")
	("mines")
	("grad")
	("rpg_rus")
	("rpg_usa")
	("rpg_nato")
	("atgm_rus")
	("atgm_usa")
	("atgm_nato")
	("type63_cn")
	("sam_rus")
	("sam_usa")
	("sam_nato")
	("manpads_rus")
	("manpads_usa")
	("manpads_nato")
	{item "bullet122_RUS" "rok" "d30ammo" "ammo" 1 {max 24}{value 15}}
	{item "bullet122_CN" "fg" "d30ammo" "ammo" 1 {max 24}{value 10}}
	{item "bullet122_CN" "rok" "d30ammo" "ammo" 1 {max 2}{value 20}}
	{item "bullet125_h_rus rok ammo" 1 {max 6}{value 10}}
	{item "tur_kobra ammo" 1 {max 6}{value 10}}
	{item "tur_kombat ammo" 1 {max 6}{value 10}}
	{item "bullet125_RUS rok ammo" 1 {max 6}{value 10}}
	{item "bullet125_RUS_z apcr ammo" 1 {max 20}{value 2}}
	{item "bullet125_RUS_m apcr ammo" 1 {max 20}{value 2}}
	{item "bullet125_RUS_v apcr ammo" 1 {max 20}{value 2}}
	{item "bullet125_RUS apcr ammo" 1 {max 20}{value 2}}
	{item "bullet125_RUS_s2 apcr ammo" 1 {max 20}{value 2}}
	{item "bullet125_RUS apcr_h ammo" 1 {max 20}{value 2}}
	{item "bullet125_RUS_s1 apcr ammo" 1 {max 20}{value 2}}
	{item "bullet125_RUS_a cm ammo" 1 {max 20}{value 3}}
	{item "bullet125_RUS_b cm ammo" 1 {max 20}{value 3}}
	{item "bullet125_RUS cm ammo" 1 {max 20}{value 3}}
	{item "bullet125_RUS cm_e ammo" 1 {max 10}{value 3}}
	{item "bullet125_RUS fg ammo" 1 {max 25}{value 3}}
	{item "bullet125_RUS_e apcr ammo" 1 {max 20}{value 2}}
	{item "bullet125_RUS_p apcr ammo" 1 {max 20}{value 2}}
	{item "bullet125_RUS_o fg ammo" 1 {max 25}{value 3}}
	{item "bullet152_RUS rok ammo" 1 {max 20}{value 15}}
	{item "bullet152_RUS fg ammo" 1 {max 40}{value 15}}
	{item "bullet152_RUS_r fg ammo" 1 {max 40}{value 15}}
	{item "bullet152_RUS_a fg bullet152_RUS ammo" 1 {max 40}{value 15}}
	{item "3vof34 ammo" 1 {max 20}{value 35}}
	{item "bullet152_RUS_korr2 fg bullet152_RUS ammo" 1 {max 30}{value 15}}
	{item "bullet152_RUS_h fg ammo" 1 {max 20}{value 25}}
)
(define "mp_cwr_nso_patrol"
	{extender "supply_zone"
		{resupply ("nso_ground_items")}
		{radius 10}
		{resupplyPeriod 4}
		{regenerationPeriod 2.3}
		{limit 500}
	}
	("supply_decal")
)

(define "mp_cwr_nso_heavy"
	{extender "supply_zone"
		{resupply
			("nso_ground_items")
			("203mm")
			("tochka")
			("atacms")
			("iskander")
			("smerch")
			("lars2")
			("m270")
			("air_stuff_rus")
			("air_stuff_usa")
			("air_stuff_nato")
			("hj400")
		}
		("irg_heavy_zone_settings")
	}
	("supply_decal")
)

(define "mp_cwr_nso_artpvo"
	{extender "supply_zone"
		{resupply
			{item "82mm of ammo" 4 {max 32} {value 3}}
			{item "bullet100_RUS fg ammo" 1 {max 17} {value 3}}
			{item "bullet100_RUS ap ammo" 1 {max 15} {value 3}}
			{item "bullet120_RUS 120mm_nona fg ammo" 1 {max 20} {value 8}}
			{item "bullet120_RUS 120mm_nona rok ammo" 1 {max 10} {value 12}}
			{item "bullet122_RUS fg ammo" 1 {max 24} {value 10}}
			{item "bullet122_RUS cm ammo" 1 {max 5} {value 3}}
			{item "bullet122_RUS rok ammo" 1 {max 12} {value 15}}
			{item "bullet152_RUS fg ammo" 1 {max 20} {value 15}}
			{item "bullet152_RUS_r fg ammo" 1 {max 10} {value 20}}
			{item "bullet152_RUS rok ammo" 1 {max 10} {value 25}}
			{item "bullet152_RUS_h fg ammo" 1 {max 20} {value 25}}
			{item "bullet152_RUS_a fg ammo" 1 {max 20} {value 15}}
			{item "ammo 240mm_Mortar fg" 1 {max 10} {value 35}}
			{item "grad fg ammo" 10 {max 40} {value 50}}
			{item "grad rok ammo" 8 {max 40} {value 100}}
			{item "ammo 9m27f" 4 {max 16} {value 90}}
			{item "ammo 140mm_a22 fg" 4 {max 22} {value 30}}
			{item "ammo C5 fg" 8 {max 64} {value 14}}
			{item "nso_a200 fg ammo" 8 {max 8} {value 160}}
			("tochka")
			{item "ammo r17mp 8f44" 1 {max 2} {value 300}}
			{item "strela10 9m333 ammo" 2 {max 8} {value 9}}
			{item "9m33_rocket ammo" 2 {max 6} {value 20}}
			{item "9m311 ammo" 2 {max 8} {value 25}}
			("UAV_molniya")
			("autocannons_rus")
		}
		{radius 10}
		{resupplyPeriod 8}
		{regenerationPeriod 2.4}
		{limit 500}
	}
	("supply_decal")
)
