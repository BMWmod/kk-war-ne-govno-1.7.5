{
	"safir_dshk_irn"
	{
		on spawn
		{
			add_view	"flash_gun_big"			"flashbarrel1"			"Foresight1"
		}
		{
			add_view 	"smoke_zenit" 	"zenite_smoke" 		"foresight1"
		}
		{
			add_view "zenit_gilz"		"shell"	"fxshell"
		}
	}
	{
		on fire "gun"
		{
			view start "flashbarrel1"
		}
		{
			view start "shell"
		}
		{
			kill_delay "flashbarrel1"
		}
		{
			delay 0.08 "flashbarrel1"
			{
				view pause "flashbarrel1"
			}
			{
				view pause "shell"
			}
		}
	}
}
