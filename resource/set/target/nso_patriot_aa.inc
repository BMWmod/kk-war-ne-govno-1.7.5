{selector
	{type "nso_patriot_aa"}
	{group
		{select {class fpv_kamikaze}}
		{select {class small_UAV_kamikaze}}
		{select {class medium_UAV_kamikaze}}
		{select {class small_UAV}}
		{sort {class fpv_kamikaze} time_to_aim}
		{sort {class small_UAV_kamikaze} time_to_aim}
		{sort {class medium_UAV_kamikaze} time_to_aim}
		{sort distance}
	}
	{group
		{ignore {class proj_rus_antirad}}
		{ignore {class proj_usa_antirad}}
		{sort {attacking}}
		{sort distance}
	}
}
