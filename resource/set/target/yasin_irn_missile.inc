(define "yasin_irn_selector"
{selector
    {type "yasin_irn_%x"}
    {group
        {sort {in_range 5000} {class proj_yasin_irn_gps_%x}}
        {ignore {class proj_yasin_irn_gps_%a}}
        {ignore {class proj_nasr_irn_gps_00}}
        {ignore {class proj_nasr_irn_gps_01}}
        {ignore {class proj_bina_irn_gps_00}}
        {ignore {class proj_bina_irn_gps_01}}
    }
}
)
("yasin_irn_selector" x(00) a(01))
("yasin_irn_selector" x(01) a(00))
