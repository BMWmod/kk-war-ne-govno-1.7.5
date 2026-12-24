;Toyota Hilux, second model (2026-12-24): civil coats at random as on the present units, smoke of the launchers; the engine sound comes with the word "toyota" in the .def files
{"toyota_hilux_transport_v2"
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
{"toyota_hilux_dshkm_v2"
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
{"toyota_hilux_spg9_v2"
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
	{on fire "gun"
		{spawn "proj_probe" "Foresight1" x}
		{spawn "startsmoke" "tail" x}
		{spawn "startsmoke" inv_normal}
	}
}
{"toyota_hilux_kornet_v2"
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
	{on fire "gun"
		{spawn "proj_probe" "Foresight1" x {tags add "Foresight1"}}
		{spawn "startsmoke" "tail" x}
		{spawn "startsmoke" inv_normal}
	}
}
