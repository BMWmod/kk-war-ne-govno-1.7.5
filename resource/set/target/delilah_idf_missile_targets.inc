;Delilah (IDF): the satellite guidance of the cruise knows only the high point, the seeker of the dive only the point on the ground
(define "delilah_idf_targets"
	{proj_%missilename_high
		{"usa_gps cwps2" {volume "target"}}
		{"usa_gps cwps2" {ground}}
	}
	{proj_%missilename_gps
		{"delilah_tv cwps2" {volume "target"}}
		{"delilah_tv cwps2" {ground}}
	}
)
("delilah_idf_targets" missilename(delilah_idf))
("delilah_idf_targets" missilename(delilah_idf_01))
