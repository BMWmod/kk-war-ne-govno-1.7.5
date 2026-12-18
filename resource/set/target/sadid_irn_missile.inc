(define "sadid_irn_selector"
{selector
    {type "sadid_irn_%x"}
    {group
        {sort {in_range 5000} {class proj_sadid_irn_gps_%x}}
        {ignore {class proj_sadid_irn_gps_%a}}
        {ignore {class proj_sadid_irn_gps_%b}}
        {ignore {class proj_sadid_irn_gps_%c}}
    }
}
)
("sadid_irn_selector" x(00) a(01) b(02) c(03))
("sadid_irn_selector" x(01) a(00) b(02) c(03))
("sadid_irn_selector" x(02) a(00) b(01) c(03))
("sadid_irn_selector" x(03) a(00) b(01) c(02))
