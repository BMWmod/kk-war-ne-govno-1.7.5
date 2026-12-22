;Ro'em (2026-12-22): Elbit's automatic 155 mm howitzer on the Oshkosh 10x10. Sounds of the Caesar; the shot as "135-180mm_sph_gun", with the recoil clip and without the blast wave at the muzzle, which stands over the own cab.
{"roem_idf"
	("caesar_sound")
	{on spawn
		{add_view "exhaust_dark" "engine_steam1" "FXsmoke1"}
		{add_view "smoke_zenit" "zenite_smoke" "foresight1"}
	}
	{on fire "gun"
		("tank_gun")
		{ani_play "fire"}
		{spawn "dust_shot_big" "basis"}
		{spawn "canon_gaub_fire" "Foresight1" x}
	}
}
