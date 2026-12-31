; Tochka-U that Iron Dome can intercept (2026-12-28, tested in LAN matches): the launcher fires its usual round, invisible and harmless (tochka.f.ammo,
; tag tbm_round); where it ends, terra-interactive_stuff.inc makes the warhead tochka_bm high above that point; it falls about 18 s.
{"tochka_y"
	{on fire "rock"
		{delay 0.4 {spawn "tochka_boost" "shooter00" x}}	; after the round has left, else the round hits it
	}
}
{"tbm_proj_point"
	{on spawn overload	; keeps it: a "proj_point" entity is deleted 2 s after spawn (Missile_M.inc)
		{tags add "tbm_point"}
	}
}
{"tochka_boost"
	{on spawn overload
		{gravity 1}
		{impulse forward 3000 com}
		{delay 6 {delete}}
	}
	{on blast_hit overload}
	{on blast overload}
	{on contact overload}
	{on grounded on overload {delete}}
	{on pierce overload}
}
{"tochka_bm"
	{on spawn overload
		{gravity 1}
		{impulse up 0 com}	; no push, but it starts the physics: without it the body hangs in the air
		{delay 30 {delete}}
	}
	{on grounded on overload
		{call "tbm_boom"}
	}
	{on contact overload	; the inherited handler of the Cold War missiles deletes the body at the first touch, before "grounded"
		{if effector "proj_dummy"
		else effector "projectile_impactor"	; an interceptor: its own blast decides (blast_hit)
		else {call "tbm_boom"}
		}
	}
	{on "destroyed_by_ground" overload {call "tbm_boom"}}
	{on "detonate" overload {call "tbm_boom"}}
	{on blast_hit overload	; a Tamir's blast: shot down
		{if not tagged "tbm_done" {tags add "tbm_done"} {tags add "tbm_intercepted"} {spawn "ex_air_big"} {delete}}
	}
	{on "tbm_boom"
		{if not tagged "tbm_done" {tags add "tbm_done"} {stuff_detonate}}
	}
}
