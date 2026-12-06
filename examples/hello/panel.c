/* panel.c — the example plugin's hub page: one section, one line of text and a switch whose value is kept in the plugin's own
   settings file (the host hands its path). Build: cc -shared -fPIC -O2 -I../../include panel.c -o panel.so */
#include <spatialhub/plugin.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  const ShpPanelHost *host;
  int on;
} Hello;

static void save(Hello *h) {
  FILE *f = fopen(h->host->config_path, "w");
  if (f) fprintf(f, "on = %d\n", h->on), fclose(f);
}
static void *create(const ShpPanelHost *host) {
  Hello *h = calloc(1, sizeof *h);
  h->host = host;
  FILE *f = fopen(host->config_path, "r");
  if (f) {
    if (fscanf(f, "on = %d", &h->on) != 1) h->on = 0;
    fclose(f);
  }
  return h;
}
static void destroy(void *self) { free(self); }
static int note(void *self, uint32_t page, char *out, size_t size) {
  Hello *h = self;
  return snprintf(out, size, "%s", h->host->tr(h->host->context, h->on ? "Encendido" : "Apagado"));
}
static void row(Hello *h, uint32_t kind, const char *id, const char *label, int value) {
  ShpRow r;
  memset(&r, 0, sizeof r);
  r.struct_size = sizeof r, r.kind = kind, r.id = id, r.label = h->host->tr(h->host->context, label), r.value = value;
  h->host->add_row(h->host->context, &r);
}
static void rows(void *self, uint32_t page) {
  Hello *h = self;
  row(h, SHP_ROW_SECTION, NULL, "Hola", 0);
  row(h, SHP_ROW_INFO, NULL, "Esta página viene de un complemento.", 0);
  row(h, SHP_ROW_SWITCH, "on", "Encendido", h->on);
}
static int apply(void *self, uint32_t page, const ShpAction *a) {
  Hello *h = self;
  if (strcmp(a->id, "on") != 0) return 0;
  h->on = !h->on;
  save(h);
  return 1;
}
static const ShpPage kPages[] = {{"main", "Hola", NULL, NULL, 0}};
static const ShpPanelModule kModule = {sizeof(ShpPanelModule), SHP_ABI_VERSION, "hello", "1.0.0", 1, kPages, create, destroy, NULL, note, rows,
                                       apply, NULL};
const ShpPanelModule *shp_panel_entry(uint32_t host_abi) { return host_abi == SHP_ABI_VERSION ? &kModule : NULL; }
