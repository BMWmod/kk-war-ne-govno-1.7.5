;Only the ground marker is a valid automatic target for this tube.
(define "bullseye_idf_targets"
	{proj_%missilename_gps
		{"bullseye_tv cwps2" {volume "target"}}
		{"bullseye_tv cwps2" {ground}}
	}
)
("bullseye_idf_targets" missilename(bullseye_idf))
("bullseye_idf_targets" missilename(bullseye_idf_01))
