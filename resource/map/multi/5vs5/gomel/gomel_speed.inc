; Only newly available ground vehicles enter the batch. Process all teams.
; Keep the temporary selection local to this sequence (no delays between actions).
{"gomel/ground_speed"
	{autoreset}
	{condition
		{terms
			{"1.entities"
				{selector
					{source advanced}
					{ignore_captured_by_user 0}
					{group
						{include
							{prop {prop gml_drive}}
							{state {state operatable}}
						}
						{exclude
							{state {state inactive}}
							{tag {tag gml_speed_set}}
						}
					}
				}
			}
		}
	}
	{actions
		{"entity_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{include
						{prop {prop gml_drive}}
						{state {state operatable}}
					}
					{exclude
						{state {state inactive}}
						{tag {tag gml_speed_set}}
					}
				}
			}
			{tag_add gml_speed_pending}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v24}}}
				}
			}
			{movement {speed_kph 48} {max_speed_kph 48}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v15}}}
				}
			}
			{movement {speed_kph 30} {max_speed_kph 30}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v32}}}
				}
			}
			{movement {speed_kph 64} {max_speed_kph 64}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v33}}}
				}
			}
			{movement {speed_kph 66} {max_speed_kph 66}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v34}}}
				}
			}
			{movement {speed_kph 68} {max_speed_kph 68}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v35}}}
				}
			}
			{movement {speed_kph 70} {max_speed_kph 70}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v36}}}
				}
			}
			{movement {speed_kph 72} {max_speed_kph 72}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v37}}}
				}
			}
			{movement {speed_kph 74} {max_speed_kph 74}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v38}}}
				}
			}
			{movement {speed_kph 76} {max_speed_kph 76}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v39}}}
				}
			}
			{movement {speed_kph 78} {max_speed_kph 78}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v40}}}
				}
			}
			{movement {speed_kph 80} {max_speed_kph 80}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v41}}}
				}
			}
			{movement {speed_kph 82} {max_speed_kph 82}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v42}}}
				}
			}
			{movement {speed_kph 84} {max_speed_kph 84}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v43}}}
				}
			}
			{movement {speed_kph 86} {max_speed_kph 86}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v44}}}
				}
			}
			{movement {speed_kph 88} {max_speed_kph 88}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v45}}}
				}
			}
			{movement {speed_kph 90} {max_speed_kph 90}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v47}}}
				}
			}
			{movement {speed_kph 94} {max_speed_kph 94}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v48}}}
				}
			}
			{movement {speed_kph 96} {max_speed_kph 96}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v49}}}
				}
			}
			{movement {speed_kph 98} {max_speed_kph 98}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v50}}}
				}
			}
			{movement {speed_kph 100} {max_speed_kph 100}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v51}}}
				}
			}
			{movement {speed_kph 102} {max_speed_kph 102}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v52}}}
				}
			}
			{movement {speed_kph 104} {max_speed_kph 104}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v53}}}
				}
			}
			{movement {speed_kph 106} {max_speed_kph 106}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v54}}}
				}
			}
			{movement {speed_kph 108} {max_speed_kph 108}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v55}}}
				}
			}
			{movement {speed_kph 110} {max_speed_kph 110}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v56}}}
				}
			}
			{movement {speed_kph 112} {max_speed_kph 112}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v57}}}
				}
			}
			{movement {speed_kph 114} {max_speed_kph 114}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v58}}}
				}
			}
			{movement {speed_kph 116} {max_speed_kph 116}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v59}}}
				}
			}
			{movement {speed_kph 118} {max_speed_kph 118}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v60}}}
				}
			}
			{movement {speed_kph 120} {max_speed_kph 120}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v61}}}
				}
			}
			{movement {speed_kph 122} {max_speed_kph 122}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v63}}}
				}
			}
			{movement {speed_kph 126} {max_speed_kph 126}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v65}}}
				}
			}
			{movement {speed_kph 130} {max_speed_kph 130}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v68}}}
				}
			}
			{movement {speed_kph 136} {max_speed_kph 136}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v69}}}
				}
			}
			{movement {speed_kph 138} {max_speed_kph 138}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v70}}}
				}
			}
			{movement {speed_kph 140} {max_speed_kph 140}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v72}}}
				}
			}
			{movement {speed_kph 144} {max_speed_kph 144}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v74}}}
				}
			}
			{movement {speed_kph 148} {max_speed_kph 148}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v78}}}
				}
			}
			{movement {speed_kph 156} {max_speed_kph 156}}
		}
		{"actor_state"
			{selector
				{source advanced}
				{ignore_captured_by_user 0}
				{group
					{select {tag {tag gml_speed_pending}}}
					{include {prop {prop gml_v110}}}
				}
			}
			{movement {speed_kph 220} {max_speed_kph 220}}
		}
		{"entity_state"
			{selector
				{ignore_captured_by_user 0}
				{tag gml_speed_pending}
			}
			{tag_add gml_speed_set}
			{tag_remove gml_speed_pending}
		}
		{"delay" {time 0.5}}
	}
}
