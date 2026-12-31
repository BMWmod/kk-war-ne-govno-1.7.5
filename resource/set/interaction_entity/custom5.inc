; Antonivskyi bridge (map multi/5vs5/antonivka): a tile of the carriageway takes a hole from a heavy shell or bomb.
; Energy of the blast wave: 120 mm mortar, 122 mm and heavier shells, FAB-250 = 11 (small hole, the next hit makes it big), FAB-500 and heavier 22+ (big hole at once).
; The strip of 8 m in the middle of the bridge and the girders have no volume here, so the bridge never falls and vehicles can always pass.
; A tile with a hole is an obstacle where the hole is (it has the class "nothing" before), so the search for a way keeps the wheels off its edge.
; Only names of flags that exist already (the engine has 128 of them and all are taken).
{"antoniv_deck"
	{on blast
		{if volume "body"
			{if min_energy 20
				{set "sliced" 1}
			}
		}
	}
	{on break_armor
		{if volume "body"
			{call "deck_break"}
		}
	}
	{on "deck_break"
		{if not "last_stage"
			{if not "delayed_change_model"
				{set "delayed_change_model" 1}
				{delay 0.1
					{set "delayed_change_model" 0}
					{if "sliced"
						{set "last_stage" 1}
						{set_skeleton "_xx"}
					else "x_skeleton_set"
						{set "last_stage" 1}
						{set_skeleton "_xx"}
					else
						{set "x_skeleton_set" 1}
						{set_skeleton "_x"}
					}
					{change_obstacle "hole"}
					{call "deck_debris"}
				}
			}
		}
	}
	{on "deck_debris"
		{start_sound "crush/big/concrete"}
		{spawn "stone_hit_br_big" "fx1"}
		{spawn "spheredust_big" "fx1"}
		{spawn "stone_hit_big" "fx2"}
		{spawn "circledust_norm" "fx2"}
		{spawn "stone_hit_big" "fx3"}
		(define "cut_piece"
			{tear "piece_small_concrete" bone "piece%0"
				{volumes enable contact}
				{impulse up 5 2 dir 3.5 2.5 rnd_dir 5 no_position}
			}
		)
		("cut_piece" args 0)
		("cut_piece" args 1)
		("cut_piece" args 2)
		("cut_piece" args 3)
		("cut_piece" args 4)
		("cut_piece" args 5)
	}
}
; fences, kerbs, railings, signs and jetties of the same map: a broken piece is no obstacle any more
{"antoniv_small construction"
	{on "change_model"
		{delay 0.2
			{area disable}
		}
	}
}
; their fragments fly without touching vehicles, else a lorry gets stuck on a piece of a guard rail
{"antoniv_small small parts construction"
	{on "cut_pieces" overload
		{volumes disable contact}
		{tear "piece_medium_steel_construction" bone "piece0"
			{impulse up 2 1 dir 2.5 0.8 no_position}
		}
		{tear "piece_medium_steel_construction" bone "piece1"
			{impulse up 2 1 dir 2.5 0.8 no_position}
		}
		{tear "piece_medium_steel_construction" bone "piece2"
			{impulse up 2 1 dir 2.5 0.8 no_position}
		}
		{tear "piece_medium_steel_construction" bone "piece3"
			{impulse up 2 1 dir 2.5 0.8 no_position}
		}
	}
}
