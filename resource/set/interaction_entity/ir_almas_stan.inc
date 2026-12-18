{
	"ir_almas_stan"
	{
		on fire "gun"
		{
			delay 0.1
			{
				spawn "almas_irn_carrier" "foresight1" x
			}
		}
	}
	{
		on "cut_parts" overload
		{
			add_view "smoke_dead_norm" "deathfx" "FXfire1"
		}
		{
			view start "deathfx"
		}
		(define "cut_part"
		{
			tear "piece_medium_steel" bone %0
			{
				impulse up 8 1 dir 5 2 cx 5 2 cy 5 2 rnd_dir 10 no_position
			}
			{
				call "check_delete_part"
			}
		}
		)			("cut_part" args "part1")			("cut_part" args "part2")			("cut_part" args "part3")
		{
			delay 14
			{
				view stop "deathfx"
			}
		}
	}
}
