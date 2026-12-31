;Folding net shell over the turret, Leopard 2A4 and 2A6 and M1A1SA of Ukraine (2026-12-31). The button "special ability" raises and lowers it, also in the middle of the movement.
;Tag "cage_up" = raised or on its way up. The stock button of a tank (main gun off / on) is replaced.
;The nets hang on bones of their own (cage_w13l .. cage_w16r, hidden in the mdl, the clip shows them): a soft net on the bone of a field that is torn off would be drawn anywhere. Fields without a mesh: shieldl13 .. shieldr16; a field that is shot away takes its net with it (on break).
;The model gives the clip "cage" (about 3 s, first frame = lowered = pose of the mdl, last frame = raised). With the shell up the tank sees 20 % less far:
; - every sight of the def stands there twice, under two names (two visors of one name do not work, the second overwrites the first): "gunner" with its vision and "gunner_cage" with the vision "<name>_cage" (0.8 of the radius, set/vision/cage_visions.inc).
; - long sights: their bones hang below cage_eye1..n. In the last tenth of a second of the clip these go 30 m down (an eye below the ground sees nothing) and back against their own looking direction by 20 % of the range on the fog, because the fog takes only x and y of an eye: vehicle_main 8.5 m, tank_driver 8.5, vehicle_main_IR 12.9, vehicle_top_mgun 12.8, tank_gunner_optic_2g 16.2, _IR_2g 18.6, _IR_3g 20.5.
; - short sights: their bones hang below cage_low1..n, 30 m below the ground in the pose of the mdl; the clip lifts them to their place in the same tenth of a second.
; - the sight of a panorama: panorama bone -> cage_eye / cage_low -> its bone, so that both scan. A sight on a weapon bone gets a bone of its own, the weapon must not sink.
(define "cage_ukr"
	{on spawn
		{link_sound "cage_move" "vehicle/other/hatch_out"}
	}
	{on "specability" overload
		{if crew_in_place "driver"
			{call "cage_switch"}
		else crew_in_place "gunner"
			{call "cage_switch"}
		else crew_in_place "commander"
			{call "cage_switch"}
		else crew_in_place "gunner2"
			{call "cage_switch"}
		}
	}
	{on break
		{if component "shieldl13"
			{bone hide "cage_w13l"}
		else component "shieldr13"
			{bone hide "cage_w13r"}
		else component "shieldl14"
			{bone hide "cage_w14l"}
		else component "shieldr14"
			{bone hide "cage_w14r"}
		else component "shieldl15"
			{bone hide "cage_w15l"}
		else component "shieldr15"
			{bone hide "cage_w15r"}
		else component "shieldl16"
			{bone hide "cage_w16l"}
		else component "shieldr16"
			{bone hide "cage_w16r"}
		}
	}
	{on "cage_switch"
		{if tagged "cage_up"
			{tags remove "cage_up"}
			{ani_play "cage" -1 resume}
		else
			{tags add "cage_up"}
			{ani_play "cage" 1 resume}
		}
		{play_sound "cage_move"}
		;the clip switches all nets on when the shell rises: those of lost fields are hidden once more, right after the start and when it is up
		{delay 0.1 {call "cage_lost"}}
		{delay 3.4 {call "cage_lost"}}
	}
	{on "cage_lost"
		{if not work "shieldl13" {bone hide "cage_w13l"}}
		{if not work "shieldr13" {bone hide "cage_w13r"}}
		{if not work "shieldl14" {bone hide "cage_w14l"}}
		{if not work "shieldr14" {bone hide "cage_w14r"}}
		{if not work "shieldl15" {bone hide "cage_w15l"}}
		{if not work "shieldr15" {bone hide "cage_w15r"}}
		{if not work "shieldl16" {bone hide "cage_w16l"}}
		{if not work "shieldr16" {bone hide "cage_w16r"}}
	}
)
