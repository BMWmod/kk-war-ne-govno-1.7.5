;Sights under a raised folding cage (interaction_entity/cage_ukr.inc, 2026-12-31): copies of the sights in vision_main.inc with 0.8 of the radius, everything else alike.
;Used by the Leopard 2A4 / 2A6 and the M1A1SA of Ukraine. Whoever changes the radius of an original changes it here as well.
{"vehicle_main_cage"
	("uncover" u(5))
	("h_fov" h(50))
	("v_fov" v(140))
	("radius" r(40))
	("eyes" firing_ir(1))
}
{"vehicle_main_IR_cage"
	("uncover" u(25))
	("h_fov" h(50))
	("v_fov" v(140))
	("radius" r(40))
	("eyes_IR" firing_ir(1.15))
}
{"tank_driver_cage"
	("uncover" u(3))
	("h_fov" h(50))
	("v_fov" v(20))
	("radius" r(40))
	("eyes" firing_ir(1))
}
{"vehicle_top_mgun_cage"
	("uncover" u(5))
	("h_fov" h(90))
	("v_fov" v(140))
	("radius" r(60))
	("eyes" firing_ir(1))
}
{"tank_gunner_optic_2g_cage"
	("uncover" u(5))
	("h_fov" h(15))
	("v_fov" v(140))
	("radius" r(76))
	{rules
		("vision_new_optic_human_cannon_ground")
		("vision_new_optic_vehicle_ground")
	}
	{mods {stand 1}}
}
{"tank_gunner_optic_IR_2g_cage"
	("uncover" u(35))
	("h_fov" h(15))
	("v_fov" v(140))
	("radius" r(76))
	{rules
		("vision_new_optic_IR_human_cannon_ground")
		("vision_new_optic_IR_vehicle_ground")
	}
	{mods {stand 1}}
}
{"tank_gunner_optic_IR_3g_cage"
	("uncover" u(35))
	("h_fov" h(15))
	("v_fov" v(140))
	("radius" r(84))
	{rules
		("vision_new_optic_IR_human_cannon_ground")
		("vision_new_optic_IR_vehicle_ground")
	}
	{mods {stand 1}}
}
