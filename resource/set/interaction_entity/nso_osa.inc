{"nso_osa"
	("btr80_sound")

	; The lift and the scan both animate the dish. Start the scan only after the lift.
	{on move on
		{set "osa_moving" 1}
		{call "osa_stow"}
	}
	{on move off
		{set "osa_moving" 0}
		{call "osa_check"}
	}
	{on operatable on {delay 0.1 {call "osa_check"}}}
	{on operatable off {call "osa_stow"}}
	{on break
		{if component "additional_triplex" {call "osa_stow"}}
	}
	{on repair {delay 0.1 {call "osa_check"}}}
	{on "cwsh_radar_on" {delay 0.1 {call "osa_check"}}}
	{on "cwsh_radar_off" {call "osa_stow"}}
	{on "emit_antiradar"}
	{on "osa_check"
		{if not operatable {call "osa_stow"}
		else "osa_moving" {call "osa_stow"}
		else tagged "radar_off" {call "osa_stow"}
		else tagged "cwsh_passive" {call "osa_stow"}
		else tagged "cwsh_tempdisable_radar" {call "osa_stow"}
		else tagged "no_power" {call "osa_stow"}
		else tagged "stabilizer_damaged" {call "osa_stow"}
		else not work "additional_triplex" {call "osa_stow"}
		else not "osa_raised"
			{set "osa_raised" 1}
			{ani_play "radar_lift" +1 resume callback}
			{delay 2.5 "osa_ready" {call "osa_scan"}}
		else "osa_turning"
			{with_linked_entity "vehicle9" {call "start"}}
		}
	}
	{on animation_end "radar_lift" {call "osa_scan"}}
	{on "osa_scan"
		{if "osa_raised"
			{if not "osa_turning"
				{kill_delay "osa_ready"}
				{set "osa_turning" 1}
				{ani_wind "radar_lift" end}
				{ani_play "radar_loop" loop}
				{ani_play "visor_radar" -1}
				{with_linked_entity "vehicle9" {call "start"}}
			}
		}
	}
	{on "osa_stow"
		{kill_delay "osa_ready"}
		{if "osa_raised"
			{set "osa_raised" 0}
			{if "osa_turning"
				{set "osa_turning" 0}
				{ani_stop "radar_loop"}
				{ani_wind "radar_loop" begin}
				{ani_play "visor_radar"}
				{ani_play "radar_lift" -1}
			else
				{ani_play "radar_lift" -1 resume}
			}
		}
		{with_linked_entity "vehicle9" {call "stop"}}
	}

	{on spawn
		{ani_wind "radar_lift" begin}
		{delay 0.3 {call "osa_check"}}
		{add_view	 "startsmoke_big"	"shooter00"	"tail00"}
		{add_view	 "startsmoke_big"	"shooter01"	"tail01"}
		{add_view	 "startsmoke_big"	"shooter02"	"tail02"}
		{add_view	 "startsmoke_big"	"shooter03"	"tail03"}
		{add_view	 "startsmoke_big"	"shooter04"	"tail04"}
		{add_view	 "startsmoke_big"	"shooter05"	"tail05"}
	}

	{on fire "gun2"
	(define "fire_barrel"				name "%0"
	{delay 0.1
	{spawn "9m33_missile_carrier" "shooter%0"   x}
	}
	{ani_play "fire"}
	{view start "shooter%0"}
	{delay 0.42						{view pause "shooter%0"}
	}
	)
	{if    ("fire_barrel" args 00)				  else ("fire_barrel" args 01)				  else ("fire_barrel" args 02)				  else ("fire_barrel" args 03)				  else ("fire_barrel" args 04)				  else ("fire_barrel" args 05)
		}
	}
}
