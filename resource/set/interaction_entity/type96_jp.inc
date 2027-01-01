; type96_jp.inc: Type 96 of Japan (1 Jan 2027): sounds of the Stryker, the gunner stands in the ring behind the 12.7 mm gun (as on m113a_v2)
{"type96_jp"
	{on "update_hatch_on_spawn" ("update_hatch" wind(true) place(gunner))}
	("update_hatch_event" event(operatable on) place(gunner))
	("update_hatch_event" event(operatable off) place(gunner))
	("update_hatch_event" event(crew in) place(gunner))
	("update_hatch_event" event(crew out) place(gunner))
	("zpu_params" gunner(gunner) zpu_mgun(mgun) anim(into_hatch_high) pose(seat_gunner_stand))
	("stryker_sound")
}
