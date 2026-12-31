; Elbrus that Iron Dome can intercept (2026-12-28): the launcher fires its usual round, invisible and harmless (r17mp.8f44.ammo, tag r17_round);
; where it ends, terra-interactive_stuff.inc makes the warhead elbrus_bm high above that point; it falls about 18 s. Same scheme as tochka_bm.inc.
{"nso_r17"
	{on fire "gun"
		{delay 0.4 {spawn "elbrus_boost" "rocket00" x}}	; after the round has left, else the round hits it
	}
}
{"elbrus_boost"
	{on spawn overload
		{gravity 1}
		{impulse forward 3000 com}
		{delay 6 {delete}}
	}
	{on blast_hit overload}
	{on blast overload}
	{on contact overload}
	{on grounded on overload}
	{on pierce overload}
}
{"elbrus_bm"
	{on spawn overload
		{gravity 1}
		{impulse up 0 com}	; no push, but it starts the physics: without it the body hangs in the air
		{delay 30 {delete}}
	}
	{on grounded on overload
		{call "ebm_boom"}
	}
	{on contact overload	; the inherited handler of the Cold War missiles deletes the body at the first touch, before "grounded"
		{if effector "proj_dummy"
		else effector "projectile_impactor"	; an interceptor: its own blast decides (blast_hit)
		else {call "ebm_boom"}
		}
	}
	{on "destroyed_by_ground" overload {call "ebm_boom"}}
	{on "detonate" overload {call "ebm_boom"}}
	{on blast_hit overload	; a Tamir's blast: shot down
		{if not tagged "ebm_done" {tags add "ebm_done"} {tags add "ebm_intercepted"} {spawn "ex_air_big"} {delete}}
	}
	{on "ebm_boom"
		{if not tagged "ebm_done" {tags add "ebm_done"} {stuff_detonate}}
	}
}
