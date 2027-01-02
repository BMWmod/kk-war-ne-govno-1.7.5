
{"kamaz_hj400"
	{on spawn			
 		{Volumes "ammo_storage_main" enable contact bullet blast}			
 		{Volumes "ammo_storage_main1" enable contact bullet blast}			
 		{set "radar_up" 0}		
 	}		
 	("9k72_sound")	   
 	{on fire "gun2" 	      		
 		{spawn "dust_shot_big_3" "basis"}	      		
 		{spawn "dust_shot_big_3" "FXtraceL4"}	      		
 		{spawn "dust_shot_big_3" "FXtraceR4"}			
 		{if not "radar_up"				
 			{Volumes "ammo_storage_main" disable contact bullet blast}				
 			{set "radar_up" 1}	      		
 			{spawn "startsmoke_otrk" "rocket000"}			
 				else				
 				{Volumes "ammo_storage_main1" disable contact bullet blast}				
 				{set "radar_up" 0}	      		
 				{spawn "startsmoke_otrk" "rocket001"}				
 				{delay 300 					
 					{Volumes "ammo_storage_main" enable contact bullet blast}					
 					{Volumes "ammo_storage_main1" enable contact bullet blast}				
 				}			
 			}
 		{if rand 0.10
			{Spawn "cw_explosion_1000kg"}
		}				
 	}		
 		{on break_armor			
 			{if volume "cabin" {components "cabin" break} 			
 				else volume "cabin_back" {components "cabin_back" break} 			
 			}		
 		}		
 		{on pierce			
 			{if component "ammo_storage_main"				
 			{spawn "ex_anti_size5" "Gun_rot"}				
 			{spawn "hj400_ammo" "basis" x {stuff_detonate}}				
 			{call "_explosion"}			
 			}		
 		}		
 		{on bullet_hit			
 			(define "check_break_glass"			     
 				else volume "glass%0"				
 				{volumes "glass%0" disable bullet contact blast}		 		
 				{spawn "glass_hit2" "glass%0" x}		 		
 				{delay 0.1				 	
 				{bone cut "glass%0"}		 		
 				}			
 			)			
 			{if stuff "radar_ammo"	                                         			
 				else stuff "laser_ammo"			
 				else stuff "rus_IR_ff_beam ammo"			
 				else stuff "usa_IR_ff_beam ammo"			
 				else stuff "IR_ff_ammo"			
 				("check_break_glass" args 1)			
 				("check_break_glass" args 2)			
 				("check_break_glass" args 3)			
 				("check_break_glass" args 4)			
 				("check_break_glass" args 5)			
 				("check_break_glass" args 6)			
 				("check_break_glass" args 7)			
 			}		
 		}		
 		{on break 			
	 		{if component "cabin"  
	 			{spawn "tank_die_particle" "cabin"}			
	 				else component "cabin_back" {spawn "tank_die_particle" "Engine"}			
	 		}		
 		}		
 		{on repair 			
 			{if component "cabin"			else component "cabin_back"			}		
 		}		
 		{on "update_lights"			
 			{if rain {ani_play "rain" loop} else {ani_stop "rain"}}		
 		}		
 		{on "explosion"			
 			{set "big_explosion" 0}			
 			{if explosive_amount 50				
	 			{blastwave c4 25 r0 15 r1 35}				
	 			{spawn "train_die" "basis"}				
	 			{set "big_explosion" 1}				
	 			{con "big explosive"}			
 			}		
 		}
}

{"osa_akm"
  	
	{on spawn			
	{add_view	 "flash_gun_big"	"shooter00"	"shooter00"}			
	{add_view	 "flash_gun_big"	"shooter01"	"shooter01"}
	{add_view	 "flash_gun_big"	"shooter02"	"shooter02"}			
	{add_view	 "flash_gun_big"	"shooter03"	"shooter03"}
	{add_view	 "flash_gun_big"	"shooter04"	"shooter04"}	{add_view	 "flash_gun_big"	"shooter05"	"shooter05"}	
	{add_view	 "startsmoke_big"	"shooter00"	"shooter00"}			
	{add_view	 "startsmoke_big"	"shooter01"	"shooter01"}
	{add_view	 "startsmoke_big"	"shooter02"	"shooter02"}			
	{add_view	 "startsmoke_big"	"shooter03"	"shooter03"}	
	{add_view	 "startsmoke_big"	"shooter04"	"shooter04"}
	{add_view	 "startsmoke_big"	"shooter05"	"shooter05"}
	}		
	{on fire "gun" 			
	(define "fire_barrel"				name "%0"					
	{delay 0.1 
	{spawn "osa_missile_carrier" "shooter%0"   x}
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


{"tochka_y"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("9k72_sound")	  
}
{"fpv_drone"		
	{on "add_movement_sound" overload			
		{link_sound "engine_start"		"vehicle/airborne/small_UAV/small_UAV_start"		}			
		{link_sound "engine_work"		"vehicle/airborne/small_UAV/small_UAV_work"			}			
		{link_sound "engine_stop"		"vehicle/airborne/small_UAV/small_UAV_stop"			}		
	}		
	{on "link_flare_fx" overload}		
	{on "engine_on"			
		{if not "engine_started"				
			{set "engine_started" 1}				
			{play_sound "engine_start"}				
			{ani_play "engine_start" callback}			
		}		
	}		
	{on animation_end "engine_start"			
		{ani_play "engine_work" loop}			
		{play_sound "engine_work" 1}		
	}		                                                                           		                        		
	;mark -> self-guided carrier (as Switchblade/Lancet); launched from "basis",
	;FPV models have no "foresight_spawn" bone used by the "loitering_munition" macro
	{on fire "mark"
		{volumes disable all}
		{spawn "fpv_drone_carrier" "basis" x}
		{bone hide "basis"}
		{delete}
	}
	{on fire "attack"
		{volumes disable all}
		{spawn "fpv_drone_carrier" "basis" x}
		{bone hide "basis"}
		{delete}
	}
}
{"fpv_drone"

	{on "specability"
		{if chassis "wheel"		
			{spawn "fpv_drone_ammo" "basis" x}
			{delete}
		}
	}
	{on "add_movement_sound" overload			
	{link_sound "engine_start"		"vehicle/airborne/small_UAV/small_UAV_start"}			
	{link_sound "engine_work"		"vehicle/airborne/small_UAV/small_UAV_work"}			
	{link_sound "engine_stop"		"vehicle/airborne/small_UAV/small_UAV_stop"	}	
				
	}				
}
{"sting_ukr"
	{on "add_movement_sound" overload
		{link_sound "engine_start"		"vehicle/airborne/small_UAV/small_UAV_start"}
		{link_sound "engine_work"		"vehicle/airborne/small_UAV/small_UAV_work"}
		{link_sound "engine_stop"		"vehicle/airborne/small_UAV/small_UAV_stop"}
	}
	{on "link_flare_fx" overload}
	{on "engine_on"
		{if not "engine_started"
			{set "engine_started" 1}
			{play_sound "engine_start"}
			{ani_play "engine_start" callback}
		}
	}
	{on animation_end "engine_start"
		{ani_play "engine_work" loop}
		{play_sound "engine_work" 1}
	}
	;the marking round has left, the drone goes on as a guided one
	{on fire "attack"
		{volumes disable all}
		{spawn "sting_carrier" "basis" x}
		{bone hide "basis"}
		{delete}
	}
	{on "specability"
		{if chassis "wheel"
			{spawn "sting_ammo" "basis" x}
			{delete}
		}
	}
}
(define "hand_fold"	;the station is shut and bare while a man holds it as a thing taken from a car
	{on spawn {call "hand_check"}}
	{on "hand_check"
		{if linked {if not tagged "in_hand" {tags add "in_hand"} {ani_play "inhand"}} else tagged "in_hand" {tags remove "in_hand"} {ani_play "unhand"}}
		{if crew_in_place "driver" {if not tagged "fpv_carried" {tags add "fpv_carried"} {ani_play "lift"}} else tagged "fpv_carried" {tags remove "fpv_carried"} {ani_play "lower"}}	;a man carries it: up to his palms (lift.anm), set down: back (2026-12-29)
		{delay 0.4 {call "hand_check"}}
	}
)
{"drone_antenna_fpv_ukr"	;its link point 150 m ahead is off while the aerial is carried, lies in a car or is destroyed
	{on spawn {call "aerial_check"}}
	{on "aerial_check"
		{if linked {if not tagged "in_hand" {tags add "in_hand"} {ani_play "inhand"}} else tagged "in_hand" {tags remove "in_hand"} {ani_play "unhand"}}
		{if crew_in_place "driver" {if not tagged "fpv_carried" {tags add "fpv_carried"} {ani_play "lift"}} else tagged "fpv_carried" {tags remove "fpv_carried"} {ani_play "lower"}}	;a man carries it: up to his palms (lift.anm), set down: back (2026-12-29)
		{if linked {with_linked_entity "beam" {auto_operatable 0}}
			else tagged "destroyed" {with_linked_entity "beam" {auto_operatable 0}}
			else crew_in_place "driver" {with_linked_entity "beam" {auto_operatable 0}}
			else {with_linked_entity "beam" {auto_operatable 1}}
		}
		{delay 0.4 {call "aerial_check"}}
	}
}
{"drone_antenna_ukr"	;the tag is the link for /map/fpv_operators.inc: none while the aerial is carried, lies in a car or is destroyed
	{on spawn {call "aerial_check"}}
	{on "aerial_check"
		{if linked {if not tagged "in_hand" {tags add "in_hand"} {ani_play "inhand"}} else tagged "in_hand" {tags remove "in_hand"} {ani_play "unhand"}}
		{if crew_in_place "driver" {if not tagged "fpv_carried" {tags add "fpv_carried"} {ani_play "lift"}} else tagged "fpv_carried" {tags remove "fpv_carried"} {ani_play "lower"}}	;a man carries it: up to his palms (lift.anm), set down: back (2026-12-29)
		{if linked {tags remove "fpv_aerial_up"}
			else tagged "destroyed" {tags remove "fpv_aerial_up"}
			else crew_in_place "driver" {tags remove "fpv_aerial_up"}
			else {tags add "fpv_aerial_up"}
		}
		{delay 0.4 {call "aerial_check"}}
	}
}
{"drone_station_ukr" ("hand_fold")}
{"drone_station_fpv" ("hand_fold")}
{"sting_ukr"	;one station of the Sting flies one drone, see /map/fpv_operators.inc
	{on spawn
		{tags add "sting_new"}
		{call "fpv_check"}
	}
	{on "fpv_check"
		{if tagged "fpv_refused" {spawn "sting_ammo" "basis" x {impulse up 0.3 com}} {delete}}
		{delay 0.3 {call "fpv_check"}}
	}
}
;what the Sting may hunt: drones of every size, no aeroplane and no helicopter
{"vision_lev_UAV" {on spawn {tags add "sting_prey"}}}
{"vision_lev_small_UAV" {on spawn {tags add "sting_prey"}}}
{"vision_lev_drone_UAV" {on spawn {tags add "sting_prey"}}}
;map.info of some maps ({texMod desert}, {texMod winter}, {texMod 2}) repaints everything bought there; these keep the coat of Ukraine
{"mi-24p_ukr" {on spawn {delay 0.2 {tex_mod "ukr"}}}}
{"mi17_b8_ukr" {on spawn {delay 0.2 {tex_mod "ukr"}}}}
{"mig-29s_r73_ukr" {on spawn {delay 0.2 {tex_mod "ukraine"}}}}
{"mig-29s_aasm_ukr" {on spawn {delay 0.2 {tex_mod "ukraine"}}}}
;no German crosses on the machines of Ukraine, on sand and snow either
{"leopard_2a6_dz" {on spawn {delay 0.2 {tex_mod "bez_hresta"}}}}
{"marder_1a3_ukr" {on spawn {delay 0.2 {tex_mod "bez_hresta"}}}}
{"gepard_ua" {on spawn {delay 0.2 {tex_mod "bez_hresta"}}}}
{"pzh2000_ua" {on spawn {delay 0.2 {tex_mod "bez_hresta"}}}}
{"fennek_ukr" {on spawn {delay 0.2 {tex_mod "bez_hresta"}}}}
{"fpv_drone"	;flies only with an operator at the station, see /map/fpv_operators.inc
	{on spawn
		{tags add "fpv_new"}
		{call "fpv_check"}
	}
	{on "fpv_check"
		{if tagged "fpv_refused" {spawn "fpv_drone_ammo" "basis" x {impulse up 0.3 com}} {delete}}
		{delay 0.3 {call "fpv_check"}}
	}
}
{"fpv_drone120"	;flies only with an operator at the station, see /map/fpv_operators.inc
	{on spawn
		{tags add "fpv_new"}
		{call "fpv_check"}
	}
	{on "fpv_check"
		{if tagged "fpv_refused" {spawn "fpv_drone120_ammo" "basis" x {impulse up 0.3 com}} {delete}}
		{delay 0.3 {call "fpv_check"}}
	}
}
{"sting_ammo"				{on "onThrow"	        {spawn "sting_ukr" 		"root" dir_velocity no_normal}					{delete}	    }	}
{"fpv_drone120"		
	{on "add_movement_sound" overload			
		{link_sound "engine_start"		"vehicle/airborne/small_UAV/small_UAV_start"		}			
		{link_sound "engine_work"		"vehicle/airborne/small_UAV/small_UAV_work"			}			
		{link_sound "engine_stop"		"vehicle/airborne/small_UAV/small_UAV_stop"			}		
	}		
	{on "link_flare_fx" overload}		
	{on "engine_on"			
		{if not "engine_started"				
			{set "engine_started" 1}				
			{play_sound "engine_start"}				
			{ani_play "engine_start" callback}			
		}		
	}		
	{on animation_end "engine_start"			
		{ani_play "engine_work" loop}			
		{play_sound "engine_work" 1}		
	}		                                                                           		                        		
	;mark -> self-guided carrier (as Switchblade/Lancet); launched from "basis",
	;FPV models have no "foresight_spawn" bone used by the "loitering_munition" macro
	{on fire "mark"
		{volumes disable all}
		{spawn "fpv_drone120_carrier" "basis" x}
		{bone hide "basis"}
		{delete}
	}
	{on fire "attack"
		{volumes disable all}
		{spawn "fpv_drone120_carrier" "basis" x}
		{bone hide "basis"}
		{delete}
	}
}

(include "alba_quad.inc")
(include "nso_baba_yaga.inc")
(include "nso_fpv_van.inc")
(include "nso_fpv_pickup.inc")

{"cvadropoter"

{on "specability"
	{if chassis "wheel"		
		{spawn "cvadropoter_ammo" "basis" x}
		{delete}
	}
}

{on "add_movement_sound" overload			
{link_sound "engine_start"		"vehicle/airborne/small_UAV/small_UAV_start"	
}			
{link_sound "engine_work"		"vehicle/airborne/small_UAV/small_UAV_work"			
}			
{link_sound "engine_stop"		"vehicle/airborne/small_UAV/small_UAV_stop"			
}	
			
}					
}

{"fpv_drone_b_ammo"			{on "change"			{spawn "fpv_drone_ammo" "root" x}										{delete}		}	}	
{"fpv_drone_ammo"			{on "onThrow"	        {spawn "fpv_drone" 		"root" dir_velocity no_normal}					{delete}	    }	}	
{"fpv_drone120_b_ammo"		{on "change"			{spawn "fpv_drone120_ammo" "root" x}									{delete}		}	}	
{"fpv_drone120_ammo"		{on "onThrow"	        {spawn "fpv_drone120" "root" dir_velocity no_normal}					{delete}	    }	}	
{"cvadropoter_b_ammo"		{on "change"			{spawn "cvadropoter_ammo" "root" x}										{delete}		}	}	
{"cvadropoter_ammo"			{on "onThrow"	        {spawn "cvadropoter" "root" dir_velocity no_normal} 					{delete}	    }	}

{"maz_537g"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("9k72_sound")	  
}
{"maz_535v"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("9k72_sound")	  
}
{"bastion_01"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("Ural375_sound")	  
}
{"2c1_gvazdika"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("Shilka_sound")	  
}

{"2c5_giacint_c"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("Msta_sound")	  
}
{"2s7_pion"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("Msta_sound")	  
}

{"btr80_ukr_detal"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("btr80_sound")	  
}
{"btr80_ukr"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("btr80_sound")	  
}

{"btr80_tral-2"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("btr80_sound")	  
}

{"btr-4e1_whth_pt"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("btr80_sound")	  
}

{"btr-4e1"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("btr80_sound")	  
}

{"btr-4e"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("btr80_sound")	  
}

{"btr-3e_whth_pt"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("btr80_sound")	  
}
{"btr60pu"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("btr80_sound")	  
}
{"btr70m"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("btr80_sound")	  
}
{"2c1_gvazdika"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("Shilka_sound")	  
}
{"mtlbu"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("Shilka_sound")	  
}
{"bmd4a_cwsm"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("bmd_sound")	  
}
{"bmd_1ksh"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("bmd_sound")	  
}
{"ampv"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("abrams_sound")
}
{"sppz_luchs"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("btr80_sound")	  
}
{"wiesel_aa"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("bmd_sound")
}
{"acv-15_aapc"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("bmd_sound")
}
{"acv-15_ifv"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("bmd_sound")
}
{"acv-aa"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("abrams_sound")
}
{"acv-aapc"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("abrams_sound")
}

{"brem-1"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("T72_sound")
}
{"t80y_net"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("T80_sound")
}
{"t-64b_ukr"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("T62_sound")
}
{"t64-55"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("T62_sound")
}
{"t64-55_v2"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("T62_sound")
}

{"m60tsabra"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("abrams_sound")
}


{"begleitpanzer_57"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("marder_sound")
}
{"marder_vts1"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("marder_sound")
}
{"asu57"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("bmd_sound")
}

{"bwp1m_puma30"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("bmp1_sound")
}

{"m901ITV"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("m113_sound")
}




{"rosomak_rak"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("boxer_sound")
}

{"ito_90m"
	{on spawn
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke"}
		{add_view	"exhaust_dark_small"	"exhaust"		"FXsmoke1"}
	}
	("tpz_sound")
}



