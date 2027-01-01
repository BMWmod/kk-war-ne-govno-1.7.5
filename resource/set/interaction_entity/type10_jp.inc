; type10_jp.inc: Type 10 of Japan (1 Jan 2027): sounds and gun of the peers, the commander mans the .50 on his cupola, panels of the ready rack in the turret's rear blow off
{"type10_jp"
	{on spawn
		{add_view "flash_gun_small" "flashbarrel3" "Foresight5"}
		{add_view "flash_gun_small" "flashbarrel4" "Foresight6"}
	}
	("leopard2_sound")
	("m256_type_gun")
	{on "update_hatch_on_spawn" ("update_hatch" wind(true) place(commander))}
	("update_hatch_event" event(operatable on) place(commander))
	("update_hatch_event" event(operatable off) place(commander))
	("update_hatch_event" event(crew in) place(commander))
	("update_hatch_event" event(crew out) place(commander))
	("zpu_params" gunner(commander) zpu_mgun(mgun1) anim(into_hatch_leo) pose(M1a1_mgun2))
	{on "blow_panels1" overload
		{tear "piece_medium_steel" bone "part1" {impulse up 5 rnd_dir 2}}
		{add_view "burnout_blow_panel1" "blow_burnout1" "FXfire_bk1"}
		{add_view "burnout_blow_panel2" "blow_burnout2" "FXfire_bk1"}
		{add_view "burnout_blow_panel3" "blow_burnout3" "FXfire_bk1"}
		{add_view "burnout_blow_panel4" "blow_burnout4" "FXfire_bk1"}
	}
	{on "_explosion" {tear "piece_medium_steel" bone "part1" {impulse up 5 rnd_dir 2}}}
}
