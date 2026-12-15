; Gomel only. Reimburse one litre per two consumed. The original tank capacity
; and initial fill stay intact. The game exposes only integer fuel comparisons
; and signed litre adjustments in mission actions.
; Process one vehicle at a time, following the Cold War fuel service pattern.
; Keep measurement and restoration in the same tick, with no delay in between.
{"gomel/fuel"
	{condition}
	{actions
		{"entity_state" {selector
			{source advanced}
			{ignore_captured_by_user 0}
			{group
				{select {tag {tag gml_speed_set}}}
				{include {state {state operatable}}}
				{exclude {state {state inactive}} {tag {tag destroyed}}}
			}
		} {tag_add gml_f_queue}}
		{"while"
			{condition
				{type entities}
				{selector {ignore_captured_by_user 0} {tag gml_f_queue}}
			}
			{"entity_state" {selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_f_queue}}}
				}
				{amount 1}
			} {tag_add gml_f_now} {tag_remove gml_f_queue}}
			{"switch"
				{"case"
					{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 0}}
					; Snapshot the integer part minus one. Strict > leaves at least one litre.
					{"if"
						{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 4096}}
						{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -4096}}
						{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_4096}}
					}
					{"if"
						{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 2048}}
						{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -2048}}
						{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_2048}}
					}
					{"if"
						{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 1024}}
						{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -1024}}
						{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_1024}}
					}
					{"if"
						{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 512}}
						{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -512}}
						{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_512}}
					}
					{"if"
						{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 256}}
						{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -256}}
						{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_256}}
					}
					{"if"
						{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 128}}
						{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -128}}
						{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_128}}
					}
					{"if"
						{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 64}}
						{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -64}}
						{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_64}}
					}
					{"if"
						{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 32}}
						{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -32}}
						{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_32}}
					}
					{"if"
						{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 16}}
						{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -16}}
						{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_16}}
					}
					{"if"
						{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 8}}
						{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -8}}
						{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_8}}
					}
					{"if"
						{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 4}}
						{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -4}}
						{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_4}}
					}
					{"if"
						{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 2}}
						{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -2}}
						{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_2}}
					}
					{"if"
						{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 1}}
						{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -1}}
						{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_1}}
					}
					; Compare most significant bits first. Ignore gains and CW service events.
					; A drop across more than one 16 L block is a bulk withdrawal.
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag cwfs_maxfuel}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag cwfs_set_fuel}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag cwfs_set_fuel_curr}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag refueller_curr}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag cwfs_refuel_me}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag destroyed}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_4096}}} {exclude {tag {tag gml_f_read_4096}}}}}}
							{"switch"
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_2048}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_1024}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_512}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_256}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_128}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_64}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_2048}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_1024}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_512}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_256}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_128}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_64}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"default"
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_spent}}
								}
							}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_4096}}} {exclude {tag {tag gml_f_prev_4096}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_2048}}} {exclude {tag {tag gml_f_read_2048}}}}}}
							{"switch"
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_1024}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_512}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_256}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_128}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_64}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_1024}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_512}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_256}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_128}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_64}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"default"
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_spent}}
								}
							}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_2048}}} {exclude {tag {tag gml_f_prev_2048}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_1024}}} {exclude {tag {tag gml_f_read_1024}}}}}}
							{"switch"
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_512}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_256}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_128}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_64}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_512}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_256}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_128}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_64}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"default"
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_spent}}
								}
							}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_1024}}} {exclude {tag {tag gml_f_prev_1024}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_512}}} {exclude {tag {tag gml_f_read_512}}}}}}
							{"switch"
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_256}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_128}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_64}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_256}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_128}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_64}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"default"
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_spent}}
								}
							}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_512}}} {exclude {tag {tag gml_f_prev_512}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_256}}} {exclude {tag {tag gml_f_read_256}}}}}}
							{"switch"
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_128}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_64}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_128}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_64}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"default"
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_spent}}
								}
							}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_256}}} {exclude {tag {tag gml_f_prev_256}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_128}}} {exclude {tag {tag gml_f_read_128}}}}}}
							{"switch"
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_64}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_64}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"default"
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_spent}}
								}
							}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_128}}} {exclude {tag {tag gml_f_prev_128}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_64}}} {exclude {tag {tag gml_f_read_64}}}}}}
							{"switch"
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_32}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"default"
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_spent}}
								}
							}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_64}}} {exclude {tag {tag gml_f_prev_64}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_32}}} {exclude {tag {tag gml_f_read_32}}}}}}
							{"switch"
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {exclude {tag {tag gml_f_read_16}}}}}}
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
								}
								{"default"
									{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_spent}}
								}
							}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_32}}} {exclude {tag {tag gml_f_prev_32}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_16}}} {exclude {tag {tag gml_f_read_16}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_spent}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_16}}} {exclude {tag {tag gml_f_prev_16}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_8}}} {exclude {tag {tag gml_f_read_8}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_spent}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_8}}} {exclude {tag {tag gml_f_prev_8}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_4}}} {exclude {tag {tag gml_f_read_4}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_spent}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_4}}} {exclude {tag {tag gml_f_prev_4}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_2}}} {exclude {tag {tag gml_f_read_2}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_spent}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_2}}} {exclude {tag {tag gml_f_prev_2}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_1}}} {exclude {tag {tag gml_f_read_1}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_spent}}
						}
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_1}}} {exclude {tag {tag gml_f_prev_1}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_gain}}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_spent}}}}}}
							; Split the sum of the two integer readings in half, rounding down.
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_4096}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 2048}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_4096}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 2048}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_2048}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 1024}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_2048}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 1024}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_1024}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 512}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_1024}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 512}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_512}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 256}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_512}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 256}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_256}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 128}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_256}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 128}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_128}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 64}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_128}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 64}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_64}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 32}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_64}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 32}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_32}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 16}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_32}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 16}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_16}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 8}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_16}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 8}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_8}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 4}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_8}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 4}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_4}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 2}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_4}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 2}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_2}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 1}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_2}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 1}}
							}
							{"switch"
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_prev_1}}} {exclude {tag {tag gml_f_read_1}}}}}}
									{"switch"
										{"case"
											{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_odd}}}}}}
											{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 1}}
											{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_odd}}
										}
										{"default"
											{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_odd}}
										}
									}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_1}}} {exclude {tag {tag gml_f_prev_1}}}}}}
									{"switch"
										{"case"
											{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_odd}}}}}}
											{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 1}}
											{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_odd}}
										}
										{"default"
											{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_odd}}
										}
									}
								}
								{"case"
									{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_1}}}}}}
									{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 1}}
								}
							}
							; Read back the corrected level as the next baseline. Keep the fraction.
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_read_4096}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_read_2048}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_read_1024}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_read_512}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_read_256}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_read_128}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_read_64}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_read_32}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_read_16}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_read_8}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_read_4}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_read_2}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_read_1}}
							{"if"
								{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 4096}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -4096}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_4096}}
							}
							{"if"
								{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 2048}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -2048}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_2048}}
							}
							{"if"
								{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 1024}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -1024}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_1024}}
							}
							{"if"
								{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 512}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -512}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_512}}
							}
							{"if"
								{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 256}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -256}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_256}}
							}
							{"if"
								{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 128}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -128}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_128}}
							}
							{"if"
								{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 64}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -64}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_64}}
							}
							{"if"
								{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 32}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -32}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_32}}
							}
							{"if"
								{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 16}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -16}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_16}}
							}
							{"if"
								{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 8}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -8}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_8}}
							}
							{"if"
								{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 4}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -4}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_4}}
							}
							{"if"
								{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 2}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -2}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_2}}
							}
							{"if"
								{condition {type inventory} {selector {ignore_captured_by_user 0} {tag gml_f_now}} {where fuel} {amount 1}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount -1}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_read_1}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_4096}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 4096}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_2048}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 2048}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_1024}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 1024}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_512}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 512}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_256}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 256}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_128}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 128}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_64}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 64}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_32}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 32}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_16}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 16}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_8}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 8}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_4}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 4}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_2}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 2}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_1}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 1}}
							}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_spent}}
						}
						{"default"
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_4096}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 4096}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_2048}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 2048}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_1024}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 1024}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_512}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 512}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_256}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 256}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_128}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 128}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_64}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 64}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_32}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 32}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_16}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 16}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_8}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 8}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_4}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 4}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_2}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 2}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_1}}}}}}
								{"inventory" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {action fuel} {amount 1}}
							}
							{"if"
								{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_gain}}}}}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_odd}}
								{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_gain}}
							}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_4096}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_prev_4096} {tag_remove gml_f_read_4096}}
						}
						{"default"
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_4096}}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_2048}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_prev_2048} {tag_remove gml_f_read_2048}}
						}
						{"default"
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_2048}}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_1024}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_prev_1024} {tag_remove gml_f_read_1024}}
						}
						{"default"
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_1024}}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_512}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_prev_512} {tag_remove gml_f_read_512}}
						}
						{"default"
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_512}}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_256}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_prev_256} {tag_remove gml_f_read_256}}
						}
						{"default"
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_256}}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_128}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_prev_128} {tag_remove gml_f_read_128}}
						}
						{"default"
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_128}}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_64}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_prev_64} {tag_remove gml_f_read_64}}
						}
						{"default"
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_64}}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_32}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_prev_32} {tag_remove gml_f_read_32}}
						}
						{"default"
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_32}}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_16}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_prev_16} {tag_remove gml_f_read_16}}
						}
						{"default"
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_16}}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_8}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_prev_8} {tag_remove gml_f_read_8}}
						}
						{"default"
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_8}}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_4}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_prev_4} {tag_remove gml_f_read_4}}
						}
						{"default"
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_4}}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_2}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_prev_2} {tag_remove gml_f_read_2}}
						}
						{"default"
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_2}}
						}
					}
					{"switch"
						{"case"
							{condition {type entities} {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag gml_f_now}}} {include {tag {tag gml_f_read_1}}}}}}
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_add gml_f_prev_1} {tag_remove gml_f_read_1}}
						}
						{"default"
							{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_1}}
						}
					}
				}
				{"default"
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_4096}}
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_2048}}
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_1024}}
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_512}}
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_256}}
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_128}}
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_64}}
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_32}}
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_16}}
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_8}}
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_4}}
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_2}}
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_prev_1}}
					{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_odd}}
				}
			}
			{"entity_state" {selector {ignore_captured_by_user 0} {tag gml_f_now}} {tag_remove gml_f_now}}
			{"delay" {time 0.01}}
		}
		{"delay" {time 1}}
		{"trigger" {name "gomel/fuel"}}
	}
}
