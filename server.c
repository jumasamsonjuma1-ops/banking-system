#include <stdio.h>
#include "mongoose.h"

/* THESE MUST MATCH RESTO_FIXED.C*/

struct items
{
    char item[20];
    int qty;
    float price;
};

struct orders
{
    char customer[50];
    char date[12];
    int numOfItems;
    struct items itm[50];
};

static void send_invoices(struct mg_connection *c)
{
    FILE *fp = fopen("restaurantBill.dat", "rb");
    struct orders o;
    int id = 0;

    mg_printf(c, "HTTP/1.1 200 Ok\r\n"
                 "Content-Type: application/json\r\n"
                 "Transfer-Encoding: chunked\r\n\r\n");
    mg_http_printf_chunk(c, "[");

    while (fp != NULL && fread(&o, sizeof o, 1, fp) == 1)
    {
        double total = 0;
        o.customer[49] = '\0';
        o.date[11] = '\0';

        for (int i = 0; i < o.numOfItems && i < 50; i++)
            total += o.itm[i].qty * o.itm[i].price;

        id++;
        mg_http_printf_chunk(c,
                             "%s{\"id\":%d,\"customer\":%m,\"date\":%m,\"total\":%.2f}",
                             id > 1 ? "," : "", id,
                             MG_ESC(o.customer), MG_ESC(o.date), total);
    }

    if (fp != NULL)
        fclose(fp);
    mg_http_printf_chunk(c, "]");
    mg_http_printf_chunk(c, "");
}

static void handle(struct mg_connection *c, int ev, void *ev_data)
{
    if (ev != MG_EV_HTTP_MSG)
        return;
    struct mg_http_message *hm = ev_data;

    if (mg_match(hm->uri, mg_str("/api/invoices"), NULL))
    {
        send_invoices(c);
    }
    else
    {
        struct mg_http_serve_opts opts = {.root_dir = "web"};
        mg_http_serve_dir(c, hm, &opts);
    }
}

int main(void)
{
    struct mg_mgr mgr;
    mg_mgr_init(&mgr);
    if (!mg_http_listen(&mgr, "http://127.0.0.1:8000", handle, NULL))
        return 1;
    printf("Open http://127.0.0.1:8000\n");
    for (;;)
        mg_mgr_poll(&mgr, 1000);
}