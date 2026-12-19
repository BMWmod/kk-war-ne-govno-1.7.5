;D9R armoured bulldozer (IDF): what it does to buildings. Works for any entity whose def has the prop "dozer".
;A tank breaks by ramming only the parts the pather lets it crush (can_crush) and only some kinds of them: fences, sheds, "small",
;"entanglement" and "cornered wall" parts. A dozer also breaks, when it rams them at 3 km/h or more along the contact normal:
;- at the first push: every other building part a tank may crush (doors, plain walls, sandbags, fences of the parts kind, ice);
;- also at the first push: anti-tank hedgehogs and concrete teeth, and the "small" parts (dumpsters, stubs) a tank may not crush;
;- at the third push: the other parts and staged constructions a tank may not crush at all (obstacle "unbreakable": factory walls, city
;  houses, mosques, posts, fuel barrels, transformers, towers). A push counts when it comes at least 1.5 s after the last counted one,
;  so the dozer backs off and rams again; each counted push raises dust.
;A part falls the same way it falls under a shell (change_model / last_stage), so its ruins, debris and slow-down are the game's own.
;The ruins stay cover for the infantry, but the volume of a ruin the dozer leans on stops blocking vehicles (the blade clears the rubble).
;Never broken or cleared by ramming: bridges and their parts ("bridge", "railway_part", bridge_wood, bridge_river_land2_concr, viaduct)
;and parts marked "unbreakable" by their props.
;No new flag names here: the engine takes at most 128 of them and the mod had 123 on 2026-12-19. The flags below exist already and mean
;nothing else on these entities: "broken_3" / "broken_2" (massive wall pieces) count the pushes, "delayed_change_model" (ice parts, which a
;dozer breaks at once) is the 1.5 s pause.
(define "d9r_dozer_push"
	{on contact
		{if effector "dozer"
			{if "sliced"
				{call "dozer_plow"}
			else
				{if "last_stage"
					{call "dozer_plow"}
				else
					{if min_speed 3
						{if can_crush
							{call "dozer_ram"}
						else
							{if not "delayed_change_model"
								{set "delayed_change_model" 1}
								{delay 1.5
									{set "delayed_change_model" 0}
								}
								{spawn "spheredust_big_short"}
								{if "broken_2"
									{call "dozer_ram"}
								else
									{if "broken_3"
										{set "broken_2" 1}
									else
										{set "broken_3" 1}
									}
								}
							}
						}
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
			{if min_speed 3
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
