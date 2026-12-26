(include "/properties/car.ext")
(include "/properties/shadow/tank.inc" scale(0.9))
(include "/properties/selection/vehicle.inc" scale(1.1))
{props "vehicle" "wheeled" "4_wheels" "car" "turret" "vision_lev03" "-tractor"}
{texmod "nso_pickup"}
{PatherId "vehicle.small"}
("armor_car_truck")
{extender "enumerator"}
{volume "driver_panel" {thickness 1}}
{volume "panel_engine_connectors" {thickness 1}}
{volume "ppu" {thickness 1}}
{volume "front_wheels" {thickness 1}}
{volume "transmission" {thickness 5}}
{volume "fuel_tank_internal_a" {thickness 3}}
{volume "body1" {tags "body"} {component "body"}}
{volume "body2" {tags "body"} {component "body"}}
{volume "turret" {tags "turret"} {component "turret"} {thickness 4}}
{volume "gun" {tags "gun"} {component "gun"} {thickness 4} {able {Obstacle 0} {Contact 0}}}

("wheel" args "wheelleft1")
("wheel" args "wheelright1")
("wheel" args "wheelleft2")
("wheel" args "wheelright2")

("crew_human" place(driver) bone(driver) door(emit1) animation(driver))
("crew_human" place(gunner) bone(commander) door(emit2) animation(gunner))
("board_animation" place(driver) board_begin(board_Kubel_driver) board_end(seat_driver_car) base(driver))
("board_animation" place(gunner) board_begin(board_Kubel_commander) board_end(seat_passenger) base(commander))
("board_animation" place(passenger1) board_begin(board_Kubel_leftpassenger) board_end(seat_passenger) base(doorl2))
("board_animation" place(passenger2) board_begin(board_Kubel_rightpassenger) board_end(seat_passenger) base(doorr2))
{placer
	{place "driver" {group "crew"} {visor "driver"}}
	{place "gunner" {group "crew"} {visor "main"}}
}
{sensor
	{visor "driver" {bone "visor1"} {vision "moto_crew"}}
}

{mass 2800}
{props "gml_drive" "gml_v60" "cwfs_fuel_80"}
{Chassis
	("CW_wheels" Mass(2.8) Turnradius(7.8) Power(195) Realspeed(113) Gamespeed(60) Range(413) Fuelvolume(95))
	("car_trace" fx("tracewheel04") step(0.09) wheell("wlf") wheelr("wrf") bonel("FXtraceL1") boner("FXtraceR1"))
	("car_trace" fx("tracewheel04") step(0.09) wheell("wlr") wheelr("wrr") bonel("FXtraceL2") boner("FXtraceR2"))
}
("two_headlights")
