;D9R armoured bulldozer (IDF): what it does to buildings. Works for any entity whose def has the prop "dozer".
;A tank breaks by ramming only the parts the pather lets it crush (can_crush) and only some kinds of them: fences, sheds, "small",
;"entanglement" and "cornered wall" parts. A dozer breaks at the first push, even creeping at 1 km/h along the contact normal
;(v2, 2026-12-19, the user asked for faster demolition; the old rule wanted three separate pushes for the heavy ones):
;- every building part and staged construction a tank may crush (doors, plain walls, sandbags, fences of the parts kind, ice);
;- anti-tank hedgehogs and concrete teeth, and the "small" parts (dumpsters, stubs) a tank may not crush;
;- the other parts and staged constructions a tank may not crush at all (obstacle "unbreakable": factory walls, city houses, mosques,
;  posts, fuel barrels, transformers, towers); these raise dust when they go.
;A part falls the same way it falls under a shell (change_model / last_stage), so its ruins, debris and slow-down are the game's own.
;The ruins stay cover for the infantry, but the volume of a ruin the dozer leans on stops blocking vehicles (the blade clears the rubble).
;Never broken or cleared by ramming: bridges and their parts ("bridge", "railway_part", bridge_wood, bridge_river_land2_concr, viaduct)
;and parts marked "unbreakable" by their props.
;No new flag names here: the engine takes at most 128 of them.
(define "d9r_dozer_push"
	{on contact
		{if effector "dozer"
			{if "sliced"
				{call "dozer_plow"}
			else
				{if "last_stage"
					{call "dozer_plow"}
				else
					{if min_speed 1
						{if not can_crush
							{spawn "spheredust_big_short"}
						}
						{call "dozer_ram"}
					}
				}
			}
		}
	}
	{on "dozer_plow"
		{volume disable contact}
	}
)
{"parts construction"
	("d9r_dozer_push")
	{on "dozer_ram"
		{if not "sliced"
			{set "blast" 0}
			{call "change_model"}
		}
	}
}
{"staged construction"
	("d9r_dozer_push")
	{on "dozer_ram"
		{if not "last_stage"
			{volumes disable contact}
			{delay 0.1
				{call "last_stage"}
			}
		}
	}
}
(define "d9r_dozer_first_push"
	{on contact
		{if effector "dozer"
			{if min_speed 1
				{call "dozer_ram"}
			}
		}
	}
)
{"antitank_hedgehog parts construction"
	("d9r_dozer_first_push")
}
{"small parts construction"
	("d9r_dozer_first_push")
}
(define "d9r_not_by_dozer"
	{on "dozer_ram" overload}
	{on "dozer_plow" overload}
)
{"unbreakable construction"
	("d9r_not_by_dozer")
}
{"bridge construction"
	("d9r_not_by_dozer")
}
{"railway_part construction"
	("d9r_not_by_dozer")
}
{"bridge_wood"
	("d9r_not_by_dozer")
}
{"bridge_river_land2_concr"
	("d9r_not_by_dozer")
}
{"viaduct"
	("d9r_not_by_dozer")
}
