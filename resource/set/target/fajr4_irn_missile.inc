(define "fajr4_irn_selector"
{selector
    {type "fajr4_irn_%x"}
    {group
        {sort {in_range 6200} {class proj_fajr4_irn_gps_%x}}
        {ignore {class proj_fajr4_irn_gps_%a}}
        {ignore {class proj_bina_irn_gps_00}}
        {ignore {class proj_bina_irn_gps_01}}
        {ignore {class proj_nasr_irn_gps_00}}
        {ignore {class proj_nasr_irn_gps_01}}
        {ignore {class proj_yasin_irn_gps_00}}
        {ignore {class proj_yasin_irn_gps_01}}
    }
}
)
("fajr4_irn_selector" x(00) a(01))
("fajr4_irn_selector" x(01) a(00))
