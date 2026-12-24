;Toyota Hilux, second model (2026-12-24): civil coats at random as on the present units, smoke of the launchers; the engine sound comes with the word "toyota" in the .def files
{"toyota_hilux_tow_v2"
	{on spawn
		{call "hilux_coat"}
	}
	{on "hilux_coat"
		{if rand 0.25
			{delay 0.05
				{tex_mod "white"}
			}
		}
		{if rand 0.25
			{delay 0.05
				{tex_mod "sand"}
			}
		}
		{if rand 0.15
			{delay 0.05
				{tex_mod "red"}
			}
		}
		{if rand 0.15
			{delay 0.05
				{tex_mod "grey"}
			}
		}
		{if rand 0.15
			{delay 0.05
				{tex_mod "green"}
			}
		}
	}
	("atgm_single_launcher" weapon(gun) foresight(foresight1) tail(tail))
}
{"toyota_hilux_t69_v2"
	{on spawn
		{call "hilux_coat"}
	}
	{on "hilux_coat"
		{if rand 0.25
			{delay 0.05
				{tex_mod "white"}
			}
		}
		{if rand 0.25
			{delay 0.05
				{tex_mod "sand"}
			}
		}
		{if rand 0.15
			{delay 0.05
				{tex_mod "red"}
			}
		}
		{if rand 0.15
			{delay 0.05
				{tex_mod "grey"}
			}
		}
		{if rand 0.15
			{delay 0.05
				{tex_mod "green"}
			}
		}
	}
}
{"toyota_hilux_ammo_v2"
	{on spawn
		{call "hilux_coat"}
	}
	{on "hilux_coat"
		{if rand 0.25
			{delay 0.05
				{tex_mod "white"}
			}
		}
		{if rand 0.25
			{delay 0.05
				{tex_mod "sand"}
			}
		}
		{if rand 0.15
			{delay 0.05
				{tex_mod "red"}
			}
		}
		{if rand 0.15
			{delay 0.05
				{tex_mod "grey"}
			}
		}
		{if rand 0.15
			{delay 0.05
				{tex_mod "green"}
			}
		}
	}
}
{"toyota_radar_v2"
	{on spawn
		{call "hilux_coat"}
	}
	{on "hilux_coat"
		{if rand 0.25
			{delay 0.05
				{tex_mod "white"}
			}
		}
		{if rand 0.25
			{delay 0.05
				{tex_mod "sand"}
			}
		}
		{if rand 0.15
			{delay 0.05
				{tex_mod "red"}
			}
		}
		{if rand 0.15
			{delay 0.05
				{tex_mod "grey"}
			}
		}
		{if rand 0.15
			{delay 0.05
				{tex_mod "green"}
			}
		}
	}
	("btr80_sound")
	("radar_lifting90_params" triplex(additional_triplex) visor(visor_radar) anim_rotate(radar_loop) anim_lift(radar_lift) marker(antirad_generator_usa))
}
