(include "../../veterancy.inc")

(define "nso_ranger_training"
	{"vision" mp_elite_officer}
	{"stealth"}
	{"field_glass"}
	{"smg" lvl_4}
	{"mgun" lvl_3}
	{"rifle" lvl_4}
	{"rocketlauncher" lvl_4}
	{"pistol" lvl_3}
	{"gra_launch" lvl_3}
	{"melee" lvl_3}
	{"avoidance" lvl_3}
	{"health" "200%"}
	{"health_regeneration" "100%"}
	{"stamina" "200%"}
	{"stamina_regeneration" "100%"}
	{"speed" 1}
	{"skill_tankgun" lev_1}
	{"skill_atgm_launcher" lev_1}
	{"skill_airgun" lev_1}
	{"skill_airgm_launcher" lev_1}
)

(define "nso_ranger"
	{perks
		("nso_ranger_training")
	}
	{veterancy ("veterancy_specnaz")}
)

(define "nso_ranger_sniper"
	{perks
		("nso_ranger_training")
		{"telescope"}
		{"aimedshot"}
	}
	{veterancy ("veterancy_specnaz")}
)
