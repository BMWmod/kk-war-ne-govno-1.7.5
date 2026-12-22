;Bullseye (IDF): every tube looks only for the marker of its own shot
(define "bullseye_idf_selector"
	{selector
		{type "%missilename"}
		{group {sort {in_range 5000} {class proj_%missilename_gps} distance}}
	}
)
("bullseye_idf_selector" missilename(bullseye_idf))
("bullseye_idf_selector" missilename(bullseye_idf_01))
