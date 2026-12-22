;Delilah (IDF): every tube looks only for the marker of its own shot
(define "delilah_idf_selector"
	{selector
		{type "%missilename"}
		{group {sort {in_range 5000} {class proj_%missilename_high} distance}}
		{group {sort {in_range 5000} {class proj_%missilename_gps} distance}}
	}
)
("delilah_idf_selector" missilename(delilah_idf))
("delilah_idf_selector" missilename(delilah_idf_01))
