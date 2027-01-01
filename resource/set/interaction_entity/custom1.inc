{"toyota_radar"		
	("btr80_sound")	  

	("radar_lifting90_params" triplex(additional_triplex) visor(visor_radar) anim_rotate(radar_loop) anim_lift(radar_lift) marker(antirad_generator_usa))				
}


{"cv9040"		
	{on spawn			
		{add_view	"flash_gun_big"			"flashbarrel5"			"Foresight5"}			
		{add_view "zenit_gilz"		"shell_mgun"	"fxshell_mg"}			}		
		("25mm_bushmaster")		
		("ajax_sound")		
		{on fire "mgun" 			
			{view start "flashbarrel5"}			
			{view start "shell_mgun"}			
			{kill_delay "flashbarrel5"}			
			{delay 0.08 "flashbarrel5"				
			{view pause "flashbarrel5"}				
			{view pause "shell_mgun"}			
		}			
		("cw_check_shooting" weap_id(mgun))		
		}	
}
{"9k33_osa_akm"		
	("btr80_sound")	  

	("radar_lifting90_params" triplex(additional_triplex) visor(visor_radar) anim_rotate(radar_loop) anim_lift(radar_lift) marker(antirad_generator_rus))	

	{on spawn	
		{add_view	 "startsmoke_big"	"shooter00"	"tail00"}			
		{add_view	 "startsmoke_big"	"shooter01"	"tail01"}			
		{add_view	 "startsmoke_big"	"shooter02"	"tail02"}		
		{add_view	 "startsmoke_big"	"shooter03"	"tail03"}		
		{add_view	 "startsmoke_big"	"shooter04"	"tail04"}		
		{add_view	 "startsmoke_big"	"shooter05"	"tail05"}			
	}
		
	{on fire "gun2" 			
	(define "fire_barrel"				name "%0"					
	{delay 0.1 
	{spawn "9m33_missile_carrier" "shooter%0"   x}
	}					
	{ani_play "fire"}					
	{view start "shooter%0"}					
	{delay 0.42						{view pause "shooter%0"}					
	}			
	)				
	{if    ("fire_barrel" args 00)				  else ("fire_barrel" args 01)				  else ("fire_barrel" args 02)				  else ("fire_barrel" args 03)				  else ("fire_barrel" args 04)				  else ("fire_barrel" args 05)		
		}		
	}			
}

(include "nso_osa.inc")

{"9k33_osa_akm_isis"		
	("btr80_sound")	  

	("radar_lifting90_params" triplex(additional_triplex) visor(visor_radar) anim_rotate(radar_loop) anim_lift(radar_lift) marker(antirad_generator_rus))	

	{on spawn	
		{add_view	 "startsmoke_big"	"shooter00"	"tail00"}			
		{add_view	 "startsmoke_big"	"shooter01"	"tail01"}			
		{add_view	 "startsmoke_big"	"shooter02"	"tail02"}		
		{add_view	 "startsmoke_big"	"shooter03"	"tail03"}		
		{add_view	 "startsmoke_big"	"shooter04"	"tail04"}		
		{add_view	 "startsmoke_big"	"shooter05"	"tail05"}			
	}
		
	{on fire "gun2" 			
	(define "fire_barrel"				name "%0"					
	{delay 0.1 
	{spawn "9m33_missile_carrier" "shooter%0"   x}
	}					
	{ani_play "fire"}					
	{view start "shooter%0"}					
	{delay 0.42						{view pause "shooter%0"}					
	}			
	)				
	{if    ("fire_barrel" args 00)				  else ("fire_barrel" args 01)				  else ("fire_barrel" args 02)				  else ("fire_barrel" args 03)				  else ("fire_barrel" args 04)				  else ("fire_barrel" args 05)		
		}		
	}			
}

{"2k12_kub"
	("Shilka_sound")
	{on spawn
		{add_view	"flash_gun_big"		"flash00"	"shooter00"}
		{add_view	"flash_gun_big"		"flash01"	"shooter01"}
		{add_view	"flash_gun_big"		"flash02"	"shooter02"}
		{add_view	"startsmoke_big"	"smoke00"	"shooter00"}
		{add_view	"startsmoke_big"	"smoke01"	"shooter01"}
		{add_view	"startsmoke_big"	"smoke02"	"shooter02"}
	}
	;3M9 is semi-active: 3m9_kub_carrier homes only on a target illuminated by 1s91_kub_radar
	{on fire "ptur"
		(define "fire_barrel"	name "%0"
			{delay 0.1
				{spawn "3m9_kub_carrier" "shooter%0" x}
			}
			{view start "flash%0"}
			{view start "smoke%0"}
			{delay 0.42
				{view pause "flash%0"}
				{view pause "smoke%0"}
			}
		)
		{if    ("fire_barrel" args 00)
		  else ("fire_barrel" args 01)
		  else ("fire_barrel" args 02)
		}
	}
}

{"1s91_kub_radar"
	("Shilka_sound")
	("radar_lifting90_params" triplex(additional_triplex) visor(visor2) anim_rotate(radar) anim_lift(radar) marker(antirad_generator_large_rus))
	;illumination radar works only while stationary, powered and intact (same rules as buk_launcher)
	{on move on
		{delay 0.1
			{call "update_radar"}
		}
	}
	{on move off
		{delay 0.1
			{call "update_radar"}
		}
	}
	{on "update_radar"
		{if tagged "radar_off"
			{weapon_work "laser" 0}
		else not work "additional_triplex"
			{weapon_work "laser" 0}
		else tagged "no_power"
			{weapon_work "laser" 0}
		else velocity 0
			{weapon_work "laser" 0}
		else
			{weapon_work "laser" 1}
		}
	}
}



{"m110_idf"
	("paladin_sound")
	{on spawn
		{add_view "exhaust_dark" "engine_steam1" "FXsmoke1"}
		{add_view "smoke_zenit" "zenite_smoke" "foresight1"}
	}
	{on fire "gun"	;as "135-180mm_sph_gun", with the recoil clip
		("tank_gun")
		{ani_play "fire"}
		{spawn "dust_shot_big" "basis"}
		{spawn "canon_gaub_fire" "Foresight1" x}
		{blastwave c4 1 r0 1.0 r1 3 bone "Foresight1"}
	}
}

;M110A2 with the new model (2026-12-23): as above; its spade goes up before it drives and down when it stands
{"m110_idf_v2"
	("paladin_sound")
	{on spawn
		{ani_wind "set" end}
		{add_view "exhaust_dark" "engine_steam1" "FXsmoke1"}
		{add_view "smoke_zenit" "zenite_smoke" "foresight1"}
	}
	{on move on {ani_play "set" -1 resume}}
	{on move off {ani_play "set" 1 resume}}
	{on fire "gun"
		("tank_gun")
		{ani_play "fire"}
		{spawn "dust_shot_big" "basis"}
		{spawn "canon_gaub_fire" "Foresight1" x}
		{blastwave c4 1 r0 1.0 r1 3 bone "Foresight1"}
	}
}

;Pereh: twelve Tamuz (Spike NLOS) missiles. The launcher and the sight mast go up when the machine stands and fold when it drives; no shot while they are down.
;The probe carries the name of the cell's bone: missile_settings2.inc starts the missile there (it knows shooter00..03, shooter_r00..03, shooter_l00..03).
{"pereh"
	("m60_sound")
	{on spawn
		{add_view "exhaust_dark" "engine_steam1" "FXsmoke1"}
		{add_view "exhaust_dark" "engine_steam2" "FXsmoke2"}
		{add_view "flash_gun_big" "shooter00" "shooter00"}	{add_view "startsmoke_big" "shooter00" "tail00"}
		{add_view "flash_gun_big" "shooter01" "shooter01"}	{add_view "startsmoke_big" "shooter01" "tail01"}
		{add_view "flash_gun_big" "shooter02" "shooter02"}	{add_view "startsmoke_big" "shooter02" "tail02"}
		{add_view "flash_gun_big" "shooter03" "shooter03"}	{add_view "startsmoke_big" "shooter03" "tail03"}
		{add_view "flash_gun_big" "shooter_r00" "shooter_r00"}	{add_view "startsmoke_big" "shooter_r00" "tail04"}
		{add_view "flash_gun_big" "shooter_r01" "shooter_r01"}	{add_view "startsmoke_big" "shooter_r01" "tail05"}
		{add_view "flash_gun_big" "shooter_r02" "shooter_r02"}	{add_view "startsmoke_big" "shooter_r02" "tail06"}
		{add_view "flash_gun_big" "shooter_r03" "shooter_r03"}	{add_view "startsmoke_big" "shooter_r03" "tail07"}
		{add_view "flash_gun_big" "shooter_l00" "shooter_l00"}	{add_view "startsmoke_big" "shooter_l00" "tail08"}
		{add_view "flash_gun_big" "shooter_l01" "shooter_l01"}	{add_view "startsmoke_big" "shooter_l01" "tail09"}
		{add_view "flash_gun_big" "shooter_l02" "shooter_l02"}	{add_view "startsmoke_big" "shooter_l02" "tail10"}
		{add_view "flash_gun_big" "shooter_l03" "shooter_l03"}	{add_view "startsmoke_big" "shooter_l03" "tail11"}
		{set "pereh_mov" 0}
		{weapon_work "gun2" 0}
		{delay 2 "pereh_up" {call "pereh_raise"}}
	}
	{on move on
		{set "pereh_mov" 1}
		{kill_delay "pereh_up"}
		{kill_delay "pereh_ready"}
		{weapon_work "gun2" 0}
		{ani_play "deploy" -1 resume}
	}
	{on move off
		{set "pereh_mov" 0}
		{delay 1.5 "pereh_up" {call "pereh_raise"}}
	}
	{on "pereh_raise"
		{if not "pereh_mov"
			{ani_play "deploy" 1 resume}
			{delay 6.2 "pereh_ready" {weapon_work "gun2" 1}}
		}
	}
	{on fire "gun2"
		{ani_play "fire"}
		{if name "00"
			{spawn "startsmoke" "shooter00" x}
			{spawn "proj_probe" "foresight1" x {tags add "shooter00"}}
			{view start "shooter00"}
			{delay 0.42 {view pause "shooter00"}}
		else name "01"
			{spawn "startsmoke" "shooter01" x}
			{spawn "proj_probe" "foresight1" x {tags add "shooter01"}}
			{view start "shooter01"}
			{delay 0.42 {view pause "shooter01"}}
		else name "02"
			{spawn "startsmoke" "shooter02" x}
			{spawn "proj_probe" "foresight1" x {tags add "shooter02"}}
			{view start "shooter02"}
			{delay 0.42 {view pause "shooter02"}}
		else name "03"
			{spawn "startsmoke" "shooter03" x}
			{spawn "proj_probe" "foresight1" x {tags add "shooter03"}}
			{view start "shooter03"}
			{delay 0.42 {view pause "shooter03"}}
		else name "04"
			{spawn "startsmoke" "shooter_r00" x}
			{spawn "proj_probe" "foresight1" x {tags add "shooter_r00"}}
			{view start "shooter_r00"}
			{delay 0.42 {view pause "shooter_r00"}}
		else name "05"
			{spawn "startsmoke" "shooter_r01" x}
			{spawn "proj_probe" "foresight1" x {tags add "shooter_r01"}}
			{view start "shooter_r01"}
			{delay 0.42 {view pause "shooter_r01"}}
		else name "06"
			{spawn "startsmoke" "shooter_r02" x}
			{spawn "proj_probe" "foresight1" x {tags add "shooter_r02"}}
			{view start "shooter_r02"}
			{delay 0.42 {view pause "shooter_r02"}}
		else name "07"
			{spawn "startsmoke" "shooter_r03" x}
			{spawn "proj_probe" "foresight1" x {tags add "shooter_r03"}}
			{view start "shooter_r03"}
			{delay 0.42 {view pause "shooter_r03"}}
		else name "08"
			{spawn "startsmoke" "shooter_l00" x}
			{spawn "proj_probe" "foresight1" x {tags add "shooter_l00"}}
			{view start "shooter_l00"}
			{delay 0.42 {view pause "shooter_l00"}}
		else name "09"
			{spawn "startsmoke" "shooter_l01" x}
			{spawn "proj_probe" "foresight1" x {tags add "shooter_l01"}}
			{view start "shooter_l01"}
			{delay 0.42 {view pause "shooter_l01"}}
		else name "10"
			{spawn "startsmoke" "shooter_l02" x}
			{spawn "proj_probe" "foresight1" x {tags add "shooter_l02"}}
			{view start "shooter_l02"}
			{delay 0.42 {view pause "shooter_l02"}}
		else name "11"
			{spawn "startsmoke" "shooter_l03" x}
			{spawn "proj_probe" "foresight1" x {tags add "shooter_l03"}}
			{view start "shooter_l03"}
			{delay 0.42 {view pause "shooter_l03"}}
		}
		("cw_check_shooting" weap_id(gun2))
	}
}
;D9R armoured bulldozer: engine and track sounds, the exhaust. What it does to buildings: d9r_dozer.inc (prop "dozer").
{"dozer"}
{"d9r"
	{on "add_movement_sound" overload
		{link_sound "move" "vehicle/tracks/T55_Tracks"}
		{link_sound "engine" "vehicle/engine/m60_work"}
		{link_sound "exhaust" "vehicle/engine/m60_start"}
		{link_sound "engine_end" "vehicle/engine/m60_end"}
	}
	{on spawn
		{add_view "exhaust_dark" "engine_steam1" "FXsmoke1"}
	}
}

;MAR-290 "Eshel ha-Yarden": four 290 mm tubes on the Centurion hull, two exhausts, smoke in front of and behind the tube that fires
{"mar290_idf"
	("m60_sound")
	{on spawn
		{add_view "exhaust_dark" "engine_steam1" "FXsmoke1"}
		{add_view "exhaust_dark" "engine_steam2" "FXsmoke2"}
	}
	{on fire "gun"
		{ani_play "fire"}
		{spawn "dust_shot_big_2" "basis"}
		{if name "00"
			{spawn "startsmoke_big" "shooter00" x}
			{spawn "startsmoke_big" "rok_tail00" x}
		else name "01"
			{spawn "startsmoke_big" "shooter01" x}
			{spawn "startsmoke_big" "rok_tail01" x}
		else name "02"
			{spawn "startsmoke_big" "shooter02" x}
			{spawn "startsmoke_big" "rok_tail02" x}
		else
			{spawn "startsmoke_big" "shooter03" x}
			{spawn "startsmoke_big" "rok_tail03" x}
		}
	}
}

{"2s7_pion"	  
	("Shilka_sound")	

	{on fire "gun" 
	     		{spawn "dust_shot_big_2" "basis"}
			{ani_play "fire"}
			{view start "flashbarrel_gun"}
			{view start "spawn_shell"}
	{delay 1
			{ani_play "reload"}}

	}	
}



{"saab_j39"
("air_multibarrel_launcher" weapon(ptur2) shooter(shooter)missile(aim-120c7) flashbarrel(shooter))				}

{"a4_skyhawk"
("air_multibarrel_launcher" weapon(ptur1) shooter(shooter_) missile(agm-65g) flashbarrel(shooter_))				}

{"su24_x59"
("air_multibarrel_launcher" weapon(ptur4) shooter(Shooter_x59_) missile(x59m) flashbarrel(Shooter_x59_))				
}
{"mig-21bis_x59"
("air_multibarrel_launcher" weapon(nar1) shooter(Shooter_0) missile(x59m) flashbarrel(Shooter_x59_))				
}		
{"su24_x31"
("air_multibarrel_launcher" weapon(ptur4) shooter(Shooter_r31_) missile(x31p) flashbarrel(Shooter_r31_))			
}	
{"su24m_storm_ukr"
;Storm Shadow: each pylon is a GPS slot. "launch_NN" tells the pointer-bullet hit which marker
;(proj_point_storm_shadow_gps_ground_NN) to drop, and storm_shadow_NN_carrier homes only on that marker,
;so two missiles can be sent to two different points.
	{on fire "ptur4"			("low_speed_bullet")
		{
		if name "00"
		{tags remove "launch_01"}
		{tags add "launch_00"}
		{spawn "startsmoke" "Shooter_r31_00" x}
		{delay 0.1 {spawn "storm_shadow_00_carrier" "Shooter_r31_00" x}}
		{view start "Shooter_r31_00"}
		{delay 0.4 {view pause "Shooter_r31_00"}}
		else name "01"
		{tags remove "launch_00"}
		{tags add "launch_01"}
		{spawn "startsmoke" "Shooter_r31_01" x}
		{delay 0.1 {spawn "storm_shadow_01_carrier" "Shooter_r31_01" x}}
		{view start "Shooter_r31_01"}
		{delay 0.4 {view pause "Shooter_r31_01"}}
		}
		("cw_check_shooting" weap_id(ptur4))
	}
	{on spawn
		{delay 0.2
			{tex_mod "ukr_pix"}
		}
	}
}
{"su24_x25"
("air_multibarrel_launcher" weapon(ptur) shooter(shooter_) missile(x_25ml_su25_ammo) flashbarrel(shooter_))				
}
{"su24_agm88"
("air_multibarrel_launcher" weapon(ptur4) shooter(AGM-86-88_shooter_) missile(agm88) flashbarrel(AGM-86-88_shooter_))			
}
{"mig-21bis_agm88" 
("air_multibarrel_launcher" weapon(ptur2) shooter(Shooter_0) missile(x31p) flashbarrel(Shooter_r31_))					
}
{"harrier_support"
("air_multibarrel_launcher" weapon(ptur_agm) shooter(shooter_) missile(agm-65g) flashbarrel(shooter_))				}



{"m113a_ser"
	{On spawn
		{Delay 0.2
			{tex_mod "un"}
		}
	}
}
{"t34-85_ser"
	{On spawn
		{Delay 0.2
			{tex_mod "balkans"}
		}
	}
}
{"mig-21bis_harm"
	{On spawn
		{Delay 0.2
			{tex_mod "serb"}
		}
	}
}
{"mig-21bis_support"
	{On spawn
		{Delay 0.2
			{tex_mod "serb"}
		}
	}
}
{"mig-21bis_bomber"
	{On spawn
		{Delay 0.2
			{tex_mod "serb"}
		}
	}
}
{"mtlb_vmk_ogon"
	{On spawn
		{Delay 0.2
			{tex_mod "medic_ua"}
		}
	}
}

{"luna_m"
    {on engine on
        {ani_play "wipers" loop}
    }
    {on engine off
        {ani_stop "wipers"}
        {ani_wind "wipers" begin}
    }
    {on fire "gun" overload
        {ani_play "recoil"}
        {spawn "startsmoke_otrk" "exhaust"}
        {spawn "dust_shot_big_3" "basis"}
        ("cw_check_shooting" weap_id(gun))
    }
}

;Storm Shadow GPS markers live 45 s instead of the generic 25 s
(include "qader_irn.inc")
(include "alba_rubezh.inc")
(include "soumar_irn.inc")
{"s2_sopka"
    {on fire "gun" overload
        ("low_speed_bullet")
        {ani_play "recoil"}
        {spawn "startsmoke" "exhaust" x}
        {delay 0.1 {spawn "s2_sopka_carrier" "sopka_start" x}}
        ("cw_check_shooting" weap_id(gun))
    }
}
{"s2_sopka_marker"
    {on spawn
        {delay 0.1 {kill_delay "gps_marker_life"}}
        {delay 45 {delete}}
    }
}
{"storm_shadow_gps_marker"
	{on spawn
		{delay 0.1 {kill_delay "gps_marker_life"}}
		{delay 45 {delete}}
	}
}

{"2k11_krug"
    ("Shilka_sound")
    ("custom_sh_multi_launcher" weapon(gun2) foresight(foresight1) tail(tail) shooter(shooter))
    ; No radar_params/sam_radar: this launcher consumes external illumination.
}

;Gomel map building parts (new_entities/gomel): when a part collapses (parts.inc change_model -> set_skeleton "_x")
;its window garrison would stay hanging on the gone attach bones; throw them off like the stock watch_tower
{"gomel_part construction"
	{on "change_model"
		{crew_throw_off up 4 1 dir 5 1 turn 0 180 forward 2 die}
	}
	;thrown wall chunks: the light stock particle piece (no building collision) instead of the cornered
	;building_part_concrete (mass 1000) that caught on the standing neighbour section and hung in the air
	{on "cut_pieces" overload
		{tear "piece_small_concrete" bone "piece0"
			{volumes enable contact}
			{impulse up 1 0.7 dir -3 1 no_position}
			{spawn "spheredust_norm" "piece0"}
		}
		{tear "piece_small_concrete" bone "piece1"
			{volumes enable contact}
			{impulse up 1 0.7 dir -3 1 no_position}
			{spawn "spheredust_norm" "piece1"}
		}
		{tear "piece_small_concrete" bone "piece2"
			{volumes enable contact}
			{impulse up 1 0.7 dir -3 1 no_position}
			{spawn "spheredust_norm" "piece2"}
		}
		{tear "piece_small_concrete" bone "piece3"
			{volumes enable contact}
			{impulse up 1 0.7 dir -3 1 no_position}
			{spawn "spheredust_norm" "piece3"}
		}
	}
}

; Passive chassis speed classes. Only the Gomel mission reads them.
{"gml_drive"}
{"gml_v15"}
{"gml_v24"}
{"gml_v32"}
{"gml_v33"}
{"gml_v34"}
{"gml_v35"}
{"gml_v36"}
{"gml_v37"}
{"gml_v38"}
{"gml_v39"}
{"gml_v40"}
{"gml_v41"}
{"gml_v42"}
{"gml_v43"}
{"gml_v44"}
{"gml_v45"}
{"gml_v47"}
{"gml_v48"}
{"gml_v49"}
{"gml_v50"}
{"gml_v51"}
{"gml_v52"}
{"gml_v53"}
{"gml_v54"}
{"gml_v55"}
{"gml_v56"}
{"gml_v57"}
{"gml_v58"}
{"gml_v59"}
{"gml_v60"}
{"gml_v61"}
{"gml_v63"}
{"gml_v65"}
{"gml_v68"}
{"gml_v69"}
{"gml_v70"}
{"gml_v72"}
{"gml_v74"}
{"gml_v78"}
{"gml_v110"}

;Iron Dome launcher (model from Nobody Except Us 2.0.25): 20 Tamir in one weapon. The pack does not turn, so the missile leaves along the aim bone gun_rot and engages all round
{"iron_dome"
	{on spawn
		{add_view "flash_gun_big" "shooter00" "shooter00"}
		{add_view "flash_gun_big" "shooter01" "shooter01"}
		{add_view "flash_gun_big" "shooter02" "shooter02"}
		{add_view "flash_gun_big" "shooter03" "shooter03"}
		{add_view "flash_gun_big" "shooter04" "shooter04"}
		{add_view "flash_gun_big" "shooter05" "shooter05"}
		{add_view "flash_gun_big" "shooter06" "shooter06"}
		{add_view "flash_gun_big" "shooter07" "shooter07"}
		{add_view "flash_gun_big" "shooter08" "shooter08"}
		{add_view "flash_gun_big" "shooter09" "shooter09"}
		{add_view "flash_gun_big" "shooter10" "shooter10"}
		{add_view "flash_gun_big" "shooter11" "shooter11"}
		{add_view "flash_gun_big" "shooter12" "shooter12"}
		{add_view "flash_gun_big" "shooter13" "shooter13"}
		{add_view "flash_gun_big" "shooter14" "shooter14"}
		{add_view "flash_gun_big" "shooter15" "shooter15"}
		{add_view "flash_gun_big" "shooter16" "shooter16"}
		{add_view "flash_gun_big" "shooter17" "shooter17"}
		{add_view "flash_gun_big" "shooter18" "shooter18"}
		{add_view "flash_gun_big" "shooter19" "shooter19"}
		{add_view "startsmoke_big" "shooter00" "tail00"}
		{add_view "startsmoke_big" "shooter01" "tail01"}
		{add_view "startsmoke_big" "shooter02" "tail02"}
		{add_view "startsmoke_big" "shooter03" "tail03"}
		{add_view "startsmoke_big" "shooter04" "tail04"}
		{add_view "startsmoke_big" "shooter05" "tail05"}
		{add_view "startsmoke_big" "shooter06" "tail06"}
		{add_view "startsmoke_big" "shooter07" "tail07"}
		{add_view "startsmoke_big" "shooter08" "tail08"}
		{add_view "startsmoke_big" "shooter09" "tail09"}
		{add_view "startsmoke_big" "shooter10" "tail10"}
		{add_view "startsmoke_big" "shooter11" "tail11"}
		{add_view "startsmoke_big" "shooter12" "tail12"}
		{add_view "startsmoke_big" "shooter13" "tail13"}
		{add_view "startsmoke_big" "shooter14" "tail14"}
		{add_view "startsmoke_big" "shooter15" "tail15"}
		{add_view "startsmoke_big" "shooter16" "tail16"}
		{add_view "startsmoke_big" "shooter17" "tail17"}
		{add_view "startsmoke_big" "shooter18" "tail18"}
		{add_view "startsmoke_big" "shooter19" "tail19"}
	}
	{on fire "gun2"
		(define "fire_barrel"
			name "%0"
			{spawn "startsmoke" "shooter%0" x}
			{delay 0.1 {spawn "tamir_carrier" "gun" x}}
			{view start "shooter%0"}
			{spawn "dust_shot_big_2" "basis"}
			{delay 0.42 {view pause "shooter%0"}}
		)
		{if
			("fire_barrel" args 00)
			else ("fire_barrel" args 01)
			else ("fire_barrel" args 02)
			else ("fire_barrel" args 03)
			else ("fire_barrel" args 04)
			else ("fire_barrel" args 05)
			else ("fire_barrel" args 06)
			else ("fire_barrel" args 07)
			else ("fire_barrel" args 08)
			else ("fire_barrel" args 09)
			else ("fire_barrel" args 10)
			else ("fire_barrel" args 11)
			else ("fire_barrel" args 12)
			else ("fire_barrel" args 13)
			else ("fire_barrel" args 14)
			else ("fire_barrel" args 15)
			else ("fire_barrel" args 16)
			else ("fire_barrel" args 17)
			else ("fire_barrel" args 18)
			else ("fire_barrel" args 19)
		}
		("cw_check_shooting" weap_id(gun2))
	}
}

;EL/M-2084, the Iron Dome radar: the antenna turns, in tow the radar is off, after unhooking it comes back when the antenna is up.
;Plain handlers, no radar_params macro: called from a custom file it once broke guided weapons on every map.
{"iron_elm"
	{on spawn
		{delay 0.1 {call "elm_link_check"}}
	}
	{on "elm_link_check"
		{delay 1.5
			{if linked
				{tags add "elm_folded"}
				{if not tagged "radar_off" {call "cwsh_radar_off"}}
			else tagged "elm_folded"
				{tags remove "elm_folded"}
				{tags add "elm_rising"}
				{delay 6 {tags remove "elm_rising"}}
			else not tagged "elm_rising"
				{if not tagged "cwsh_passive"
					{if tagged "radar_off"
						{if work "body"
							{if work "commander_triplex" {call "cwsh_radar_on"}}
						}
					}
				}
			}
			{call "elm_link_check"}
		}
	}
	{on "cwsh_radar_on"
		{if work "commander_triplex"
			{ani_play "radar" loop}
			{delay 0.1 {ani_play "visor1" -1}}
			{with_linked_entity "vehicle9" {call "start"}}
		}
	}
	{on "cwsh_radar_off"
		{ani_stop "radar"}
		{delay 0.1 {ani_play "visor1"}}
		{with_linked_entity "vehicle9" {call "stop"}}
	}
	{on "update_radar"
		{if tagged "radar_off"
			{weapon_work "radar" 0}
		else not work "commander_triplex"
			{weapon_work "radar" 0}
		else not work "body"
			{weapon_work "radar" 0}
		else not work "turret"
			{weapon_work "radar" 0}
		else tagged "no_power"
			{weapon_work "radar" 0}
		else
			{weapon_work "radar" 1}
		}
	}
	{on break
		{if component "commander_triplex" {call "cwsh_radar_off"}}
	}
	{on repair
		{if component "commander_triplex" {call "cwsh_radar_on"}}
	}
	{on "_explosion"
		{impulse up 0.1}
	}
}

{"2c1_irn"
    ("bmp1_sound")
    {on spawn
        {add_view "exhaust_dark" "engine_steam1" "FXsmoke1"}
        {add_view "smoke_zenit" "zenite_smoke" "foresight1"}
    }
    {on fire "gun"
        ("tank_gun")
        {ani_play "fire"}
        {spawn "dust_shot_big" "basis"}
        {spawn "canon_gaub_fire" "Foresight1" x}
        {blastwave c4 1 r0 1.0 r1 3 bone "Foresight1"}
    }
}

{"m109a1b_irn"
    ("paladin_sound")
    ("zpu_params" gunner(gunner2) zpu_mgun(mgun) anim(into_hatch_high) pose(seat_gunner_stand))
    {on spawn
        {add_view "exhaust_dark" "engine_steam1" "FXsmoke1"}
        {add_view "smoke_zenit" "zenite_smoke" "foresight1"}
        {add_view "zenit_gilz" "shell_m1" "fxshell"}
        {add_view "flash_gun_big" "flashbarrel3" "Foresight4"}
    }
    {on fire "gun" overload
        ("cw_check_shooting" weap_id(gun))
        ("tank_gun")
        {ani_play "fire"}
        {spawn "dust_shot_big" "basis"}
        {spawn "canon_gaub_fire" "Foresight1" x}
    }
    {on fire "mgun"
        {view start "shell_m1"}
        {kill_delay "shell_m1"}
        {delay 0.2 "shell_m1" {view pause "shell_m1"}}
    }
}
(include "raad2_sph_irn.inc")
(include "amx_auf1_v2.inc")
(include "type96_jp.inc")
(include "type16_jp.inc")
(include "type10_jp.inc")
(include "heidar41_irn.inc")
(include "m107_irn.inc")
(include "m110_irn.inc")
(include "m107_irn_v2.inc")
(include "m110_irn_v2.inc")
(include "irn_paint.inc")
(include "idf_shells.inc")
(include "d9r_dozer.inc")
(include "t84u_ukr.inc")
(include "cage_ukr.inc")
(include "cage_drones.inc")
(include "leo2_b_v2.inc")
(include "bullseye_idf.inc")
(include "puls_idf.inc")
(include "barakmx_idf.inc")
(include "stugna_p_ukr.inc")
(include "leleka_ukr.inc")
(include "m1a1_v2.inc")
(include "ip4_paint.inc")
(include "kilshon_idf.inc")
(include "m2a2_bradley.inc")
(include "m2a3_v2.inc")
(include "k21_rok.inc")
(include "roem_idf.inc")


{"nso_2s5"
    ("Shilka_sound")
    {on spawn
        {ani_wind "close" begin}
        {set "nso_2s5_ready" 1}
        {add_view "exhaust_dark" "engine_steam1" "fxsmoke1"}
        {add_view "flash_cannon_medium" "nso_2s5_flash" "foresight1"}
        {add_view "smoke_zenit" "nso_2s5_smoke" "foresight1"}
    }
    {on move on
        {kill_delay "nso_2s5_wait"}
        {set "nso_2s5_ready" 0}
        {weapon_work "gun" 0}
        {ani_play "close" +1 resume}
    }
    {on move off
        {kill_delay "nso_2s5_wait"}
        {set "nso_2s5_ready" 0}
        {weapon_work "gun" 0}
        {ani_play "close" -1 resume}
        {delay 2.1 "nso_2s5_wait"
            {set "nso_2s5_ready" 1}
            {call "nso_2s5_check"}
        }
    }
    {on operatable on {call "nso_2s5_check"}}
    {on crew in {delay 0.1 {call "nso_2s5_check"}}}
    {on "nso_2s5_check"
        {if "nso_2s5_ready"
            {if operatable {weapon_work "gun" 1}}
         else {weapon_work "gun" 0}}
    }
    {on fire "gun"
        {ani_wind "recoil" begin}
        {ani_play "recoil"}
        {spawn "canon_gaub_fire" "foresight1" x}
        {spawn "dust_shot_big" "basis"}
        {view start "nso_2s5_flash"}
        {delay 0.16
            {view pause "nso_2s5_flash"}
            {view start "nso_2s5_smoke"}
        }
        {delay 2.16 {view pause "nso_2s5_smoke"}}
    }
}
(include "tochka_bm.inc")
(include "elbrus_bm.inc")
