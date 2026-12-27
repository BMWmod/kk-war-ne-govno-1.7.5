{"t-64bm2"
	{on spawn
		{call "rand_tex"}	
	}
	{on "rand_tex"	
				(define "rand_tex" 
						{if rand %r1
							{delay 0.05 
								{tex_mod "%r2"}	
							}
						}
				)	
("rand_tex" r1(0.15) r2(serb_1))	
("rand_tex" r1(0.15) r2(serb_2))	


	}
	
}
{"t-64bm2_v2"
	{on spawn
		{call "rand_tex"}	
	}
	{on "rand_tex"	
				(define "rand_tex" 
						{if rand %r1
							{delay 0.05 
								{tex_mod "%r2"}	
							}
						}
				)	
("rand_tex" r1(0.15) r2(serb_1))	
("rand_tex" r1(0.15) r2(serb_2))	


	}
	
}
{"toyota_hilux_dshkm"
	{on spawn
		{call "rand_tex"}	
	}
	{on "rand_tex"	
				(define "rand_tex" 
						{if rand %r1
							{delay 0.05 
								{tex_mod "%r2"}	
							}
						}
				)	
("rand_tex" r1(0.25) r2(hamas1))	
("rand_tex" r1(0.25) r2(hamas2))	
("rand_tex" r1(0.10) r2(un))
("rand_tex" r1(0.15) r2(red2))
("rand_tex" r1(0.15) r2(5))

("rand_tex" r1(0.15) r2(2))

	}
	
}
{"toyota_hilux_spg9"
	{on spawn
		{call "rand_tex"}	
	}
	{on "rand_tex"	
				(define "rand_tex" 
						{if rand %r1
							{delay 0.05 
								{tex_mod "%r2"}	
							}
						}
				)	
("rand_tex" r1(0.25) r2(hamas1))	
("rand_tex" r1(0.25) r2(hamas2))	
("rand_tex" r1(0.10) r2(un))
("rand_tex" r1(0.15) r2(red2))
("rand_tex" r1(0.15) r2(5))

("rand_tex" r1(0.15) r2(2))

	}
	
}
{"toyota_hilux_ammo"
	{on spawn
		{call "rand_tex"}	
	}
	{on "rand_tex"	
				(define "rand_tex" 
						{if rand %r1
							{delay 0.05 
								{tex_mod "%r2"}	
							}
						}
				)	
("rand_tex" r1(0.25) r2(hamas1))	
("rand_tex" r1(0.25) r2(hamas2))	
("rand_tex" r1(0.10) r2(un))
("rand_tex" r1(0.15) r2(red2))
("rand_tex" r1(0.15) r2(5))

("rand_tex" r1(0.15) r2(2))

	}
	
}
{"toyota_hilux_tow"
	{on spawn
		{call "rand_tex"}	
	}
	{on "rand_tex"	
				(define "rand_tex" 
						{if rand %r1
							{delay 0.05 
								{tex_mod "%r2"}	
							}
						}
				)	
("rand_tex" r1(0.25) r2(hamas1))	
("rand_tex" r1(0.25) r2(hamas2))	
("rand_tex" r1(0.10) r2(un))
("rand_tex" r1(0.15) r2(red2))
("rand_tex" r1(0.15) r2(5))
("rand_tex" r1(0.15) r2(ter))
("rand_tex" r1(0.15) r2(2))

	}
	
}

{"stugna-p"		
	{on fire "gun2" 			
		{spawn "proj_probe" "Foresight1" x {tags add "Foresight1"}}		
	}		
	{on "cut_parts" overload			
		{add_view "smoke_dead_norm" "deathfx" "FXfire1"}			
		{view start "deathfx"}			
			(define "cut_part"				
				{tear "piece_medium_steel" bone %0					
					{impulse up 1 1 dir 5 2 cx 5 2 cy 5 2 rnd_dir 5 no_position}					
					{call "check_delete_part"}				
				}			
			)			
		("cut_part" args "part1")			
		("cut_part" args "part2")			
		("cut_part" args "part3")			
		("cut_part" args "part5")			
		("cut_part" args "gun")			
		("cut_part" args "turret")			
		{delay 14 {view stop "deathfx"}}		
	}		
}


{"btr4e"
	{on spawn			
		{add_view "smoke_zenit" 	"zenite_smoke" "foresight1"}					
 	}
	{on fire "gun" 	      	    	 
		{spawn "BMP2_canon_fire" "Foresight1" x}								
		{view start "flashbarrel_gun"}						
		{view start "smoke_add"}			
		{delay 0.16 "shell_off"			
			{view start "zenite_smoke"}
		}		
		{view pause "smoke_add"}			
		{view pause "flashbarrel_gun"}
			
		{delay 5			
			{view pause "zenite_smoke"}		
		}	
		{spawn "gilza_30mm" "fx_invers"
	        	{add_view "smoke_zenit" "smoke_shell" "fx_invers"}
			{view start "smoke_shell"}
			{impulse up 0.1 0.1 dir 4 0  cz 0.3 0.3 com }
			{delay 5
				{view pause "smoke_shell"}
                        		}
			{delay 7
				{hide 7}
			}
		}
	}
}
(define "btr-4e_sound"
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/Truck_loop_3"}
		{link_sound "engine"		"vehicle/engine/Brdm_engine_1"}
		{link_sound "rotate_turret" 	"vehicle/bmp-1_ukr/turret_b1"}
		{link_sound "exhaust"		"vehicle/engine/brdm_start"}
		{link_sound "engine_end"	"vehicle/engine/brdm_shut_off"}
	}
)
{"btr-4e"
	("atgm_single_launcher" weapon(gun2) foresight(foresight6) tail(tailR_))
}

{"btr4e1"
	{on spawn			
		{add_view "smoke_zenit" 	"zenite_smoke" "foresight1"}					
 	}
	{on fire "gun" 	      	    	 
		{spawn "BMP2_canon_fire" "Foresight1" x}								
		{view start "flashbarrel_gun"}						
		{view start "smoke_add"}			
		{delay 0.16 "shell_off"			
			{view start "zenite_smoke"}
		}		
		{view pause "smoke_add"}			
		{view pause "flashbarrel_gun"}
			
		{delay 5			
			{view pause "zenite_smoke"}		
		}	
		{spawn "gilza_30mm" "fx_invers"
	        	{add_view "smoke_zenit" "smoke_shell" "fx_invers"}
			{view start "smoke_shell"}
			{impulse up 0.1 0.1 dir 4 0  cz 0.3 0.3 com }
			{delay 5
				{view pause "smoke_shell"}
                        		}
			{delay 7
				{hide 7}
			}
		}
	}
}
(define "btr-4e_sound"
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/Truck_loop_3"}
		{link_sound "engine"		"vehicle/engine/Brdm_engine_1"}
		{link_sound "rotate_turret" 	"vehicle/bmp-1_ukr/turret_b1"}
		{link_sound "exhaust"		"vehicle/engine/brdm_start"}
		{link_sound "engine_end"	"vehicle/engine/brdm_shut_off"}
	}
)
{"btr4e1"
	("atgm_single_launcher" weapon(gun2) foresight(foresight6) tail(tailR_))
}
{"btr4e1_ptur"
	{on spawn			
		{add_view "smoke_zenit" 	"zenite_smoke" "foresight1"}					
 	}
	{on fire "gun" 	      	    	 
		{spawn "BMP2_canon_fire" "Foresight1" x}								
		{view start "flashbarrel_gun"}						
		{view start "smoke_add"}			
		{delay 0.16 "shell_off"			
			{view start "zenite_smoke"}
		}		
		{view pause "smoke_add"}			
		{view pause "flashbarrel_gun"}
			
		{delay 5			
			{view pause "zenite_smoke"}		
		}	
		{spawn "gilza_30mm" "fx_invers"
	        	{add_view "smoke_zenit" "smoke_shell" "fx_invers"}
			{view start "smoke_shell"}
			{impulse up 0.1 0.1 dir 4 0  cz 0.3 0.3 com }
			{delay 5
				{view pause "smoke_shell"}
                        		}
			{delay 7
				{hide 7}
			}
		}
	}
}
(define "btr4e_sound"
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/Truck_loop_3"}
		{link_sound "engine"		"vehicle/engine/Brdm_engine_1"}
		{link_sound "rotate_turret" 	"vehicle/bmp-1_ukr/turret_b1"}
		{link_sound "exhaust"		"vehicle/engine/brdm_start"}
		{link_sound "engine_end"	"vehicle/engine/brdm_shut_off"}
	}
)
{"btr-4e1_ptur"
	("atgm_single_launcher" weapon(gun2) foresight(foresight6) tail(tailR_))
}


;BMP-1U with Shkval turret: 30mm 2A72 + Barrier (shershen) ATGM from gun2/foresight6.
;Own prop instead of "bmp1", whose block fires a Malyutka from the missing foresight2.
{"bmp1u_shkval"
	("bmp1_sound")
	("autocannon")
	("atgm_single_launcher"
		weapon(gun2)
		foresight(foresight6)
		tail(foresight6)
	)
}


{"fv101_kastet"
	{on spawn
		{add_view "smoke_zenit" 	"zenite_smoke" "foresight1"}
	}
	{on fire "gun"
		{spawn "BMP2_canon_fire" "Foresight1" x}
		{view start "flashbarrel_gun"}
		{view start "smoke_add"}
		{delay 0.16 "shell_off"
			{view start "zenite_smoke"}
		}
		{view pause "smoke_add"}
		{view pause "flashbarrel_gun"}
		{delay 5
			{view pause "zenite_smoke"}
		}
		{spawn "gilza_30mm" "fxshell"
			{add_view "smoke_zenit" "smoke_shell" "fxshell"}
			{view start "smoke_shell"}
			{impulse up 0.1 0.1 dir 4 0  cz 0.3 0.3 com }
			{delay 5
				{view pause "smoke_shell"}
			}
			{delay 7
				{hide 7}
			}
		}
	}
	("atgm_single_launcher_small"
		weapon(gun2)
		foresight(foresight6)
		tail(tail_00)
		smoke_f(0.3)
		smoke_t(0.4)
	)
}

{"btr3e"	
	("atgm_single_launcher"
		weapon(gun2)
		foresight(foresight6)
		tail(foresight6)
	)
}


{"btr-4e1_wtht_pt"
	{on spawn			
		{add_view "smoke_zenit" 	"zenite_smoke" "foresight1"}					
 	}
	{on fire "gun" 	      	    	 
		{spawn "BMP2_canon_fire" "Foresight1" x}								
		{view start "flashbarrel_gun"}						
		{view start "smoke_add"}			
		{delay 0.16 "shell_off"			
			{view start "zenite_smoke"}
		}		
		{view pause "smoke_add"}			
		{view pause "flashbarrel_gun"}
			
		{delay 5			
			{view pause "zenite_smoke"}		
		}	
		{spawn "gilza_30mm" "fx_invers"
	        	{add_view "smoke_zenit" "smoke_shell" "fx_invers"}
			{view start "smoke_shell"}
			{impulse up 0.1 0.1 dir 4 0  cz 0.3 0.3 com }
			{delay 5
				{view pause "smoke_shell"}
                        		}
			{delay 7
				{hide 7}
			}
		}
	}
}
(define "btr-4e_sound"
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/Truck_loop_3"}
		{link_sound "engine"		"vehicle/engine/Brdm_engine_1"}
		{link_sound "rotate_turret" 	"vehicle/bmp-1_ukr/turret_b1"}
		{link_sound "exhaust"		"vehicle/engine/brdm_start"}
		{link_sound "engine_end"	"vehicle/engine/brdm_shut_off"}
	}
)



{"ptur_konkurs_2"	
	("atgm_single_launcher"
		weapon(gun)
		foresight(foresight1)
		tail(foresight1)
	)
}
{"ptur_konkurs_3"	
	("atgm_single_launcher"
		weapon(gun)
		foresight(foresight1)
		tail(foresight1)
	)
}
{"metis_m_odkb"	
	("atgm_single_launcher"
		weapon(gun2)
		foresight(foresight1)
		tail(foresight1)
	)
}

{"milan_stan_un"	
	("atgm_single_launcher"
		weapon(gun)
		foresight(foresight1)
		tail(foresight1)
	)
}
{"milan_stan_2"	
	("atgm_single_launcher"
		weapon(gun)
		foresight(foresight1)
		tail(foresight1)
	)
}
{"toyota_hilux_tow"	
	("atgm_single_launcher"
		weapon(gun)
		foresight(foresight1)
		tail(foresight1)
	)
}
{"shershen_d_stan_4"	
	("atgm_multi_launcher"
		weapon(gun)
		foresight(foresight1)
		tail(foresight1)
	)
}
{"brdm2grom"	
	("atgm_single_launcher"
		weapon(gun2)
		foresight(foresight2)
		tail(foresight2)
	)
}
	
{"hj8_stan_2"	
	("atgm_single_launcher"
		weapon(gun)
		foresight(foresight1)
		tail(foresight1)
	)
}
{"tank_avlb"
	("abrams_sound")
	{on "specability" 
		{ani_play "close" 0.1} 
                {delay 40
		{spawn "qm" "qiao" x}
                {delay 0.1
		{bone hide "Mesh08"}
		{bone cut "qiao"}}
                {delay 5
		{ani_play "close" -0.4} }}          
 	}
}
{"t-64b_ser"
	("T64_sound")
	("2a46_type_gun")
}
{"t-64b_ser_v2"
	("T64_sound")
	("2a46_type_gun")
}



{"chapparal"
	("m113_sound")	  	
	{on spawn			
	{add_view	 "flash_gun_big"	"shooter00"	"shooter00"}			
	{add_view	 "flash_gun_big"	"shooter01"	"shooter01"}
	{add_view	 "flash_gun_big"	"shooter02"	"shooter02"}			
	{add_view	 "flash_gun_big"	"shooter03"	"shooter03"}
	
	{add_view	 "startsmoke_big"	"shooter00"	"shooter00"}			
	{add_view	 "startsmoke_big"	"shooter01"	"shooter01"}
	{add_view	 "startsmoke_big"	"shooter02"	"shooter02"}			
	{add_view	 "startsmoke_big"	"shooter03"	"shooter03"}	
	}		
	{on fire "gun2" 			
	(define "fire_barrel"				name "%0"					
	{delay 0.1 
	{spawn "aim-9l_carrier" "shooter%0"   x}
	}					
	{ani_play "fire"}					
	{view start "shooter%0"}					
	{delay 0.42						{view pause "shooter%0"}					
	}			
	)				
	{if    ("fire_barrel" args 00)				  else ("fire_barrel" args 01)				  else ("fire_barrel" args 02)				  else ("fire_barrel" args 03)				 			
	}		
	}	
	}	


{"hawk"
	("m113_sound")	  	
	{on spawn			
	{add_view	 "flash_gun_big"	"shooter00"	"shooter00"}			
	{add_view	 "flash_gun_big"	"shooter01"	"shooter01"}
	{add_view	 "flash_gun_big"	"shooter02"	"shooter02"}			
	
	{add_view	 "startsmoke_big"	"shooter00"	"shooter00"}			
	{add_view	 "startsmoke_big"	"shooter01"	"shooter01"}
	{add_view	 "startsmoke_big"	"shooter02"	"shooter02"}			 	
	}		
	{on fire "ptur1" 			
	(define "fire_barrel"				name "%0"					
	{delay 0.1 
	{spawn "mim23b_ihawk_carrier" "shooter%0"   x}
	}					
	{ani_play "fire"}					
	{view start "shooter%0"}					
	{delay 0.42						{view pause "shooter%0"}					
	}			
	)				
	{if    ("fire_barrel" args 00)				  else ("fire_barrel" args 01)				  else ("fire_barrel" args 02)				 			
	}		
	}	
	}	




{"s125x2"
	("Ural375_sound")	  	
	{on spawn			
	{add_view	 "flash_gun_big"	"shooter00"	"shooter00"}			
	{add_view	 "flash_gun_big"	"shooter01"	"shooter01"}			
	
	{add_view	 "startsmoke_big"	"shooter00"	"shooter00"}			
	{add_view	 "startsmoke_big"	"shooter01"	"shooter01"}		 	
	}		
	{on fire "gun2" 			
	(define "fire_barrel"				name "%0"					
	{delay 0.1 
	{spawn "s125_carrier" "shooter%0"   x}
	}					
	{ani_play "fire"}					
	{view start "shooter%0"}					
	{delay 0.42						{view pause "shooter%0"}					
	}			
	)				
	{if    ("fire_barrel" args 00)				  else ("fire_barrel" args 01)				 			
	}		
	}	
	}	


{"s125x4"	  	
	{on spawn			
	{add_view	 "flash_gun_big"	"shooter00"	"shooter00"}			
	{add_view	 "flash_gun_big"	"shooter01"	"shooter01"}
	{add_view	 "flash_gun_big"	"shooter02"	"shooter02"}			
	{add_view	 "flash_gun_big"	"shooter03"	"shooter03"}
	
	{add_view	 "startsmoke_big"	"shooter00"	"shooter00"}			
	{add_view	 "startsmoke_big"	"shooter01"	"shooter01"}
	{add_view	 "startsmoke_big"	"shooter02"	"shooter02"}			
	{add_view	 "startsmoke_big"	"shooter03"	"shooter03"}	
	}		
	{on fire "gun2" 			
	(define "fire_barrel"				name "%0"					
	{delay 0.1 
	{spawn "s125_carrier" "shooter%0"   x}
	}					
	{ani_play "fire"}					
	{view start "shooter%0"}					
	{delay 0.42						{view pause "shooter%0"}					
	}			
	)				
	{if    ("fire_barrel" args 00)				  else ("fire_barrel" args 01)				  else ("fire_barrel" args 02)				  else ("fire_barrel" args 03)				 			
	}		
	}	
	}	




{"s75"	  			
	{on fire "gun2" 			
	{spawn "s75_carrier" "shooter00"   x}				
	}	
	}	


{"man_sv_skynex"
	; no radar_params macro here: calling it from this file broke guided weapons mod-wide - kamikaze UAVs and cruise
	; missiles flew straight past - even with no Skynex on the map, found by bisecting 2026-12-08. It gave Skynex nothing
	; anyway: no visor3 or rotate animation in its mdl, no vehicle9 link. The radar on and off switch is handled below.
	; tracking radar head  place radar, weapon skynex_track_radar : it follows targets only while the radar works. Switched off, without
	; crew, or with the head  additional_triplex  knocked out, the place is disabled. These handlers add to the ones that
	; vehicle.inc define for the same events  no overload, so nothing is replaced 
	{on "cwsh_radar_off"
		{weapon_work "radar" 0}
	}
	{on "cwsh_radar_on"
		{if work "additional_triplex"
			{weapon_work "radar" 1}
		}
	}
	{on spawn
		{add_view "smoke_zenit" 	"zenite_smoke" "foresight1"}
	}
	{on fire "gun"
		{spawn "BMP2_canon_fire" "Foresight1" x}
		{view start "flashbarrel_gun"}
		{view start "smoke_add"}
		{delay 0.16 "shell_off"
			{view start "zenite_smoke"}
		}
		{view pause "smoke_add"}
		{view pause "flashbarrel_gun"}
		{delay 5
			{view pause "zenite_smoke"}
		}
		; AHEAD: while firing, every 0.2 s lay a line of proximity sensors along the barrel  instant effect on whatever the
		; barrel points at - direct control . Rounds fired by the AI  auto fire, attack order  go to the lead point, where the
		; barrel line does not help: there the flying rounds drop their own sensors, see ahead35_det_t below
		{if not tagged "ahead35_line"
			{tags add "ahead35_line"}
			{spawn "ahead35_line" "Foresight1" x}
			{delay 0.2 {tags remove "ahead35_line"}}
		}
	}
}

; ---- 35 mm AHEAD proximity fuse  Skynex  ----
; Two sources of sensors, one effect:
;  1. ahead35_line is spawned at the muzzle and drops 13 sensors 30..420 m ahead along the barrel  entity/service/ahead35 ;
;     they live 0.7 s, so they only catch what is on the barrel line right now  direct control, hovering targets ;
;  2. every second flying round  35mm_ahead_fly, flag bone cw_ahead35_fuse  drops a sensor ahead35_det_t each 0.09 s
;     of its flight - ahead35_scan in the bullet class, dummy.inc. These follow the real trajectory  lead, drop, spread ,
;     so the fuse also works when the AI aims ahead of a moving target  auto fire, attack order .
; A sensor is an overlap-only box; an aircraft, drone or missile that gets into it takes a burst
; right at its own position, so the damage goes through the stock Cold War blast handlers:
;   helicopter  - blast 2  >=1.2 : first burst silences weapons, a burst a second later brings it down
;   plane/UAV   - blast 4.5  >=4  plus a 15% chance per burst to bring it down  stock "fall" : the blast alone only
;                 gives CW's 5% wing tear chance, a Bayraktar took hundreds of bursts
;   Tu-141      - 30% chance per burst of "tu141_down"  its own guarded kill . It is a loitering_uav too, but its "detonate"
;                 does nothing: the recon drone carries no warhead
;   small UAV   - falls;  loitering munition - detonates
;   missile     - detonates: 85 % per sensor for slow carriers (drones diving on the target), 20 % for cruise missiles
; Whatever the number of sensors, a target takes one burst per 0.18 s at most  ahead35_cd .
{"ahead35_line"
	{on spawn
		{spawn "ahead35_det_s" "sp_point1" x}
		{spawn "ahead35_det_s" "sp_point2" x}
		{spawn "ahead35_det_s" "sp_point3" x}
		{spawn "ahead35_det_s" "sp_point4" x}
		{spawn "ahead35_det_m" "sp_point5" x}
		{spawn "ahead35_det_m" "sp_point6" x}
		{spawn "ahead35_det_m" "sp_point7" x}
		{spawn "ahead35_det_m" "sp_point8" x}
		{spawn "ahead35_det_m" "sp_point9" x}
		{spawn "ahead35_det_l" "sp_point10" x}
		{spawn "ahead35_det_l" "sp_point11" x}
		{spawn "ahead35_det_l" "sp_point12" x}
		{spawn "ahead35_det_l" "sp_point13" x}
		{delay 0.1 {delete}}
	}
}
(define "ahead35_puff"		; flak puff next to the target  runs on the target 
	{if rand 0.5
		{spawn "ex_air_norm" offset 45 30 25}
	else
		{spawn "ex_air_norm" offset -40 -45 35}
	}
)
(define "ahead35_blast"		; runs on the target; one burst per 0.18 s at most
	{if not tagged "ahead35_cd"
		{tags add "ahead35_cd"}
		{delay 0.18 {tags remove "ahead35_cd"}}
		("ahead35_puff")
		{blastwave c4 %energy r0 %rin r1 %rout}
	}
)
(define "ahead35_kill"		; burst + blast, and with %chance the kill event of the target
	{if not tagged "ahead35_cd"
		{tags add "ahead35_cd"}
		{delay 0.18 {tags remove "ahead35_cd"}}
		("ahead35_puff")
		{blastwave c4 %energy r0 %rin r1 %rout}
		{if rand %chance {call "%event"}}
	}
)
(define "ahead35_call"		; same, but calls an own event of the target instead of a blast
	{if not tagged "ahead35_cd"
		{tags add "ahead35_cd"}
		{delay 0.18 {tags remove "ahead35_cd"}}
		("ahead35_puff")
		{call "%event"}
	}
)
(define "ahead35_sense"		; body of on overlap begin of a sensor: one target per sensor
	{if tagged "ahead35_used"
	else effector "tu141"
		{tags add "ahead35_used"}
		{with_effector {if altitude 2 ("ahead35_kill" energy(2) rin(4) rout(8) chance(0.3) event(tu141_down))}}
	else effector "loitering_uav"
		{tags add "ahead35_used"}
		{with_effector {if altitude 2 ("ahead35_call" event(detonate))}}
	else effector "small_UAV"
		{tags add "ahead35_used"}
		{with_effector {if altitude 2 ("ahead35_call" event(fall))}}
	else effector "Helicopter_M"
		{tags add "ahead35_used"}
		{with_effector {if altitude 2 ("ahead35_blast" energy(2) rin(4) rout(8))}}
	else effector "airborne_M"
		{tags add "ahead35_used"}
		{with_effector {if altitude 2 ("ahead35_kill" energy(4.5) rin(5) rout(9) chance(0.15) event(fall))}}
	else effector "proj_dummy"
		; speed class of the carrier ("missile_placer" speed(...)): "slow" = loitering munitions in their dive (Molniya, Geran,
		; Lancet-type carriers) and ATGMs - 85 %; "normal"/"fast" = cruise missiles (Storm Shadow, Taurus) and SAMs - 20 %
		{if effector "slow"
			{if rand 0.85
				{tags add "ahead35_used"}
				{with_effector ("ahead35_call" event(detonate))}
			}
		else
			{if rand 0.2
				{tags add "ahead35_used"}
				{with_effector ("ahead35_call" event(detonate))}
			}
		}
	}
)
{"ahead35_det"			; sensors of the barrel line
	{on spawn
		{gravity 0}
		{delay 0.7 {delete}}
	}
	{on overlap begin ("ahead35_sense")}
}
{"ahead35_det_t"		; sensor dropped by a flying round
	{on spawn
		{gravity 0}
		{delay 0.16 {delete}}
	}
	{on overlap begin ("ahead35_sense")}
}


; ALBA TOW launch effect. Keep the vehicle paint selected in its definition.
{"alba_tow_launcher"
	("atgm_single_launcher" weapon(gun) foresight(foresight1) tail(tail))
}
