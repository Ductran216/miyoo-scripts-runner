#include <SDL/SDL.h>
#include <dirent.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#define SCREEN_W 640
#define SCREEN_H 480
#define MAX_SCRIPTS 128
#define MAX_LOG_LINES 512
#define LOG_LINE_LEN 256
#define FONT_SCALE 2
#define CHAR_W (8 * FONT_SCALE)
#define CHAR_H (8 * FONT_SCALE)

static const uint8_t FONT8X8[95][8] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, {0x18,0x18,0x18,0x18,0x18,0x00,0x18,0x00},
    {0x66,0x66,0x24,0x00,0x00,0x00,0x00,0x00}, {0x24,0x7E,0x24,0x24,0x7E,0x24,0x00,0x00},
    {0x18,0x3E,0x60,0x3C,0x06,0x7C,0x18,0x00}, {0x62,0x64,0x08,0x10,0x26,0x46,0x00,0x00},
    {0x38,0x44,0x38,0x52,0x4C,0x44,0x3A,0x00}, {0x18,0x18,0x10,0x00,0x00,0x00,0x00,0x00},
    {0x0C,0x18,0x30,0x30,0x30,0x18,0x0C,0x00}, {0x30,0x18,0x0C,0x0C,0x0C,0x18,0x30,0x00},
    {0x00,0x24,0x18,0x7E,0x18,0x24,0x00,0x00}, {0x00,0x18,0x18,0x7E,0x18,0x18,0x00,0x00},
    {0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x30}, {0x00,0x00,0x00,0x7E,0x00,0x00,0x00,0x00},
    {0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x00}, {0x02,0x04,0x08,0x10,0x20,0x40,0x00,0x00},
    {0x3C,0x46,0x4A,0x52,0x62,0x42,0x3C,0x00}, {0x18,0x38,0x18,0x18,0x18,0x18,0x7E,0x00},
    {0x3C,0x42,0x02,0x1C,0x30,0x40,0x7E,0x00}, {0x3C,0x42,0x02,0x1C,0x02,0x42,0x3C,0x00},
    {0x0C,0x1C,0x2C,0x4C,0x7E,0x0C,0x0C,0x00}, {0x7E,0x40,0x7C,0x02,0x02,0x42,0x3C,0x00},
    {0x3C,0x40,0x7C,0x42,0x42,0x42,0x3C,0x00}, {0x7E,0x02,0x04,0x08,0x10,0x10,0x10,0x00},
    {0x3C,0x42,0x42,0x3C,0x42,0x42,0x3C,0x00}, {0x3C,0x42,0x42,0x3E,0x02,0x04,0x38,0x00},
    {0x00,0x18,0x18,0x00,0x18,0x18,0x00,0x00}, {0x00,0x18,0x18,0x00,0x18,0x18,0x30,0x00},
    {0x06,0x18,0x60,0x18,0x06,0x00,0x00,0x00}, {0x00,0x00,0x7E,0x00,0x7E,0x00,0x00,0x00},
    {0x60,0x18,0x06,0x18,0x60,0x00,0x00,0x00}, {0x3C,0x42,0x04,0x18,0x18,0x00,0x18,0x00},
    {0x3C,0x42,0x4E,0x52,0x4E,0x40,0x3C,0x00}, {0x18,0x24,0x42,0x7E,0x42,0x42,0x42,0x00},
    {0x7C,0x42,0x42,0x7C,0x42,0x42,0x7C,0x00}, {0x3C,0x42,0x40,0x40,0x40,0x42,0x3C,0x00},
    {0x78,0x44,0x42,0x42,0x42,0x44,0x78,0x00}, {0x7E,0x40,0x40,0x7C,0x40,0x40,0x7E,0x00},
    {0x7E,0x40,0x40,0x7C,0x40,0x40,0x40,0x00}, {0x3C,0x42,0x40,0x4E,0x42,0x42,0x3C,0x00},
    {0x42,0x42,0x42,0x7E,0x42,0x42,0x42,0x00}, {0x3C,0x18,0x18,0x18,0x18,0x18,0x3C,0x00},
    {0x1E,0x08,0x08,0x08,0x48,0x48,0x30,0x00}, {0x44,0x48,0x50,0x60,0x50,0x48,0x44,0x00},
    {0x40,0x40,0x40,0x40,0x40,0x40,0x7E,0x00}, {0x42,0x66,0x5A,0x42,0x42,0x42,0x42,0x00},
    {0x42,0x62,0x52,0x4A,0x46,0x42,0x42,0x00}, {0x3C,0x42,0x42,0x42,0x42,0x42,0x3C,0x00},
    {0x7C,0x42,0x42,0x7C,0x40,0x40,0x40,0x00}, {0x3C,0x42,0x42,0x42,0x4A,0x44,0x3A,0x00},
    {0x7C,0x42,0x42,0x7C,0x48,0x44,0x42,0x00}, {0x3C,0x42,0x40,0x3C,0x02,0x42,0x3C,0x00},
    {0x7E,0x18,0x18,0x18,0x18,0x18,0x18,0x00}, {0x42,0x42,0x42,0x42,0x42,0x42,0x3C,0x00},
    {0x42,0x42,0x42,0x42,0x24,0x24,0x18,0x00}, {0x42,0x42,0x42,0x42,0x5A,0x66,0x42,0x00},
    {0x42,0x24,0x18,0x18,0x24,0x42,0x42,0x00}, {0x42,0x24,0x18,0x18,0x18,0x18,0x18,0x00},
    {0x7E,0x04,0x08,0x10,0x20,0x40,0x7E,0x00}, {0x3C,0x30,0x30,0x30,0x30,0x30,0x3C,0x00},
    {0x40,0x20,0x10,0x08,0x04,0x02,0x00,0x00}, {0x3C,0x0C,0x0C,0x0C,0x0C,0x0C,0x3C,0x00},
    {0x18,0x24,0x42,0x00,0x00,0x00,0x00,0x00}, {0x00,0x00,0x00,0x00,0x00,0x00,0x7E,0x00},
    {0x30,0x18,0x0C,0x00,0x00,0x00,0x00,0x00}, {0x00,0x00,0x3C,0x02,0x3E,0x42,0x3E,0x00},
    {0x40,0x40,0x7C,0x42,0x42,0x42,0x7C,0x00}, {0x00,0x00,0x3C,0x42,0x40,0x42,0x3C,0x00},
    {0x02,0x02,0x3E,0x42,0x42,0x42,0x3E,0x00}, {0x00,0x00,0x3C,0x42,0x7E,0x40,0x3C,0x00},
    {0x1C,0x20,0x78,0x20,0x20,0x20,0x20,0x00}, {0x00,0x00,0x3E,0x42,0x42,0x3E,0x02,0x3C},
    {0x40,0x40,0x7C,0x42,0x42,0x42,0x42,0x00}, {0x18,0x00,0x38,0x18,0x18,0x18,0x3C,0x00},
    {0x0C,0x00,0x1C,0x0C,0x0C,0x0C,0x4C,0x38}, {0x40,0x40,0x48,0x50,0x60,0x50,0x48,0x00},
    {0x38,0x18,0x18,0x18,0x18,0x18,0x3C,0x00}, {0x00,0x00,0x6C,0x52,0x52,0x52,0x52,0x00},
    {0x00,0x00,0x7C,0x42,0x42,0x42,0x42,0x00}, {0x00,0x00,0x3C,0x42,0x42,0x42,0x3C,0x00},
    {0x00,0x00,0x7C,0x42,0x42,0x7C,0x40,0x40}, {0x00,0x00,0x3E,0x42,0x42,0x3E,0x02,0x02},
    {0x00,0x00,0x5C,0x62,0x40,0x40,0x40,0x00}, {0x00,0x00,0x3E,0x40,0x3C,0x02,0x7C,0x00},
    {0x20,0x20,0x78,0x20,0x20,0x22,0x1C,0x00}, {0x00,0x00,0x42,0x42,0x42,0x42,0x3E,0x00},
    {0x00,0x00,0x42,0x42,0x24,0x24,0x18,0x00}, {0x00,0x00,0x42,0x52,0x52,0x52,0x2C,0x00},
    {0x00,0x00,0x42,0x24,0x18,0x24,0x42,0x00}, {0x00,0x00,0x42,0x42,0x42,0x3E,0x02,0x3C},
    {0x00,0x00,0x7E,0x04,0x18,0x20,0x7E,0x00}, {0x0E,0x18,0x18,0x70,0x18,0x18,0x0E,0x00},
    {0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x00}, {0x70,0x18,0x18,0x0E,0x18,0x18,0x70,0x00},
    {0x00,0x32,0x4C,0x00,0x00,0x00,0x00,0x00}
};

typedef struct {
    char name[256];
    char path[PATH_MAX];
} ScriptItem;

static ScriptItem g_scripts[MAX_SCRIPTS];
static int g_script_count = 0;
static char g_logs[MAX_LOG_LINES][LOG_LINE_LEN];
static int g_log_count = 0;

static void fill_rect(SDL_Surface *s, int x, int y, int w, int h, uint32_t col) {
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > SCREEN_W) w = SCREEN_W - x;
    if (y + h > SCREEN_H) h = SCREEN_H - y;
    if (w <= 0 || h <= 0) return;

    SDL_Rect r = {
        (Sint16)(SCREEN_W - x - w),
        (Sint16)(SCREEN_H - y - h),
        (Uint16)w,
        (Uint16)h
    };
    SDL_FillRect(s, &r, col);
}

static void draw_char(SDL_Surface *s, int x, int y, char c, uint32_t col) {
    if (c < 32 || c > 126) c = '?';
    const uint8_t *glyph = FONT8X8[c - 32];
    for (int row = 0; row < 8; row++) {
        uint8_t bits = glyph[row];
        if (!bits) continue;
        for (int col_i = 0; col_i < 8; col_i++) {
            if (bits & (0x80 >> col_i)) {
                fill_rect(s, x + col_i * FONT_SCALE, y + row * FONT_SCALE,
                          FONT_SCALE, FONT_SCALE, col);
            }
        }
    }
}

static void draw_text(SDL_Surface *s, int x, int y, const char *txt, uint32_t col, int max_chars) {
    for (int i = 0; txt[i] && (max_chars <= 0 || i < max_chars); i++) {
        draw_char(s, x + i * CHAR_W, y, txt[i], col);
    }
}

static int cmp_scripts(const void *a, const void *b) {
    return strcmp(((const ScriptItem *)a)->name, ((const ScriptItem *)b)->name);
}

static void scan_scripts(const char *dir_path) {
    g_script_count = 0;
    DIR *d = opendir(dir_path);
    if (!d) return;

    struct dirent *ent;
    while ((ent = readdir(d)) != NULL && g_script_count < MAX_SCRIPTS) {
        size_t len = strlen(ent->d_name);
        if (len < 4 || strcmp(ent->d_name + len - 3, ".sh") != 0) continue;

        char full[PATH_MAX];
        int n = snprintf(full, sizeof(full), "%s/%s", dir_path, ent->d_name);
        if (n < 0 || (size_t)n >= sizeof(full)) continue;

        struct stat st;
        if (stat(full, &st) == 0 && S_ISREG(st.st_mode)) {
            snprintf(g_scripts[g_script_count].name, sizeof(g_scripts[g_script_count].name), "%s", ent->d_name);
            snprintf(g_scripts[g_script_count].path, sizeof(g_scripts[g_script_count].path), "%s", full);
            g_script_count++;
        }
    }
    closedir(d);
    if (g_script_count > 1) {
        qsort(g_scripts, (size_t)g_script_count, sizeof(ScriptItem), cmp_scripts);
    }
}

static void log_add_wrapped(const char *line) {
    const int max_cols = 37;
    size_t len = strlen(line);
    if (len == 0) {
        if (g_log_count < MAX_LOG_LINES) g_logs[g_log_count++][0] = '\0';
        return;
    }
    for (size_t pos = 0; pos < len && g_log_count < MAX_LOG_LINES; ) {
        size_t chunk = len - pos;
        if ((int)chunk > max_cols) chunk = (size_t)max_cols;
        memcpy(g_logs[g_log_count], line + pos, chunk);
        g_logs[g_log_count][chunk] = '\0';
        g_log_count++;
        pos += chunk;
    }
}

static uint32_t log_color(SDL_Surface *s, const char *line) {
    if (strncmp(line, "ERROR", 5) == 0 || strncmp(line, "--- FAILED", 10) == 0)
        return SDL_MapRGB(s->format, 248, 113, 113);
    if (strncmp(line, "UPDATED", 7) == 0 || strncmp(line, "REMOVED", 7) == 0 ||
        strncmp(line, "CLEANED", 7) == 0 || strncmp(line, "--- OK", 6) == 0 ||
        strncmp(line, "SUMMARY", 7) == 0)
        return SDL_MapRGB(s->format, 74, 222, 128);
    if (strncmp(line, "SKIPPED", 7) == 0)
        return SDL_MapRGB(s->format, 250, 204, 21);
    if (strncmp(line, "===", 3) == 0)
        return SDL_MapRGB(s->format, 56, 189, 248);
    return SDL_MapRGB(s->format, 226, 232, 240);
}

static void draw_frame(SDL_Surface *s, const char *title, const char *footer) {
    uint32_t bg     = SDL_MapRGB(s->format, 20, 22, 26);
    uint32_t bar    = SDL_MapRGB(s->format, 31, 36, 45);
    uint32_t accent = SDL_MapRGB(s->format, 56, 189, 248);
    uint32_t white  = SDL_MapRGB(s->format, 248, 250, 252);
    uint32_t muted  = SDL_MapRGB(s->format, 148, 163, 184);

    fill_rect(s, 0, 0, SCREEN_W, SCREEN_H, bg);
    fill_rect(s, 0, 0, SCREEN_W, 54, bar);
    fill_rect(s, 0, 54, SCREEN_W, 2, accent);
    draw_text(s, 20, 19, title, white, 37);

    fill_rect(s, 0, SCREEN_H - 44, SCREEN_W, 44, bar);
    draw_text(s, 20, SCREEN_H - 30, footer, muted, 37);
}

static void render_menu(SDL_Surface *s, int selected, int scroll) {
    uint32_t sel_bg = SDL_MapRGB(s->format, 30, 58, 95);
    uint32_t accent = SDL_MapRGB(s->format, 56, 189, 248);
    uint32_t white  = SDL_MapRGB(s->format, 248, 250, 252);
    uint32_t text   = SDL_MapRGB(s->format, 203, 213, 225);

    draw_frame(s, "SCRIPTS RUNNER", "[A] Run   [B/Menu] Exit");

    int total = g_script_count + 2;
    int visible = 9, y0 = 72, row_h = 38;

    for (int i = 0; i < visible && (scroll + i) < total; i++) {
        int idx = scroll + i;
        int y = y0 + i * row_h;
        char label[280];

        if (idx == 0) snprintf(label, sizeof(label), "[Run All Scripts (%d)]", g_script_count);
        else if (idx == total - 1) snprintf(label, sizeof(label), "[Exit]");
        else snprintf(label, sizeof(label), "%s", g_scripts[idx - 1].name);

        if (idx == selected) {
            fill_rect(s, 16, y, SCREEN_W - 32, row_h - 4, sel_bg);
            fill_rect(s, 16, y, 5, row_h - 4, accent);
            draw_text(s, 32, y + 9, label, white, 35);
        } else {
            draw_text(s, 32, y + 9, label, text, 35);
        }
    }
    SDL_Flip(s);
}

static void render_logs(SDL_Surface *s, const char *title, int scroll, int running) {
    const char *footer = running ? "Running..." : "[Up/Down] Scroll   [A/B] Back";
    draw_frame(s, title, footer);

    for (int i = 0; i < 16 && (scroll + i) < g_log_count; i++) {
        const char *ln = g_logs[scroll + i];
        draw_text(s, 20, 68 + i * 22, ln, log_color(s, ln), 37);
    }
    SDL_Flip(s);
}

static int run_single_script(SDL_Surface *s, const ScriptItem *item, const char *title) {
    char hdr[300];
    snprintf(hdr, sizeof(hdr), "=== %s ===", item->name);
    log_add_wrapped(hdr);
    render_logs(s, title, (g_log_count > 16) ? (g_log_count - 16) : 0, 1);

    int pipefd[2];
    if (pipe(pipefd) != 0) {
        log_add_wrapped("ERROR: pipe() failed");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        close(pipefd[0]);
        close(pipefd[1]);
        log_add_wrapped("ERROR: fork() failed");
        return 1;
    }
    if (pid == 0) {
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        dup2(pipefd[1], STDERR_FILENO);
        close(pipefd[1]);
        execl("/bin/sh", "sh", item->path, (char *)NULL);
        _exit(127);
    }

    close(pipefd[1]);
    FILE *fp = fdopen(pipefd[0], "r");
    if (fp) {
        char buf[512];
        while (fgets(buf, sizeof(buf), fp)) {
            size_t l = strlen(buf);
            while (l > 0 && (buf[l - 1] == '\n' || buf[l - 1] == '\r')) buf[--l] = '\0';
            log_add_wrapped(buf);
            render_logs(s, title, (g_log_count > 16) ? (g_log_count - 16) : 0, 1);
        }
        fclose(fp);
    } else {
        close(pipefd[0]);
    }

    int status = 0;
    waitpid(pid, &status, 0);
    int rc = WIFEXITED(status) ? WEXITSTATUS(status) : 1;

    char res[300];
    if (rc == 0) snprintf(res, sizeof(res), "--- OK (%s) ---", item->name);
    else snprintf(res, sizeof(res), "--- FAILED: exit %d (%s) ---", rc, item->name);
    log_add_wrapped(res);
    return rc;
}

static void show_output_loop(SDL_Surface *s, const char *title) {
    int max_scroll = (g_log_count > 16) ? (g_log_count - 16) : 0;
    int scroll = max_scroll;
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {}
    render_logs(s, title, scroll, 0);

    while (SDL_WaitEvent(&ev)) {
        if (ev.type == SDL_QUIT) return;
        if (ev.type == SDL_KEYDOWN) {
            SDLKey k = ev.key.keysym.sym;
            if (k == SDLK_UP && scroll > 0) render_logs(s, title, --scroll, 0);
            else if (k == SDLK_DOWN && scroll < max_scroll) render_logs(s, title, ++scroll, 0);
            else if (k == SDLK_SPACE || k == SDLK_RETURN ||
                     k == SDLK_LCTRL || k == SDLK_ESCAPE) return;
        }
    }
}

int main(int argc, char *argv[]) {
    const char *scripts_dir = (argc > 1 && argv[1][0]) ? argv[1] : "./scripts";
    scan_scripts(scripts_dir);

    if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;
    SDL_ShowCursor(SDL_DISABLE);
    SDL_Surface *screen = SDL_SetVideoMode(SCREEN_W, SCREEN_H, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (!screen) screen = SDL_SetVideoMode(SCREEN_W, SCREEN_H, 32, SDL_SWSURFACE);
    if (!screen) {
        SDL_Quit();
        return 1;
    }

    SDL_EnableKeyRepeat(250, 60);
    int total = g_script_count + 2, selected = 0, scroll = 0, running = 1;
    render_menu(screen, selected, scroll);

    SDL_Event ev;
    while (running && SDL_WaitEvent(&ev)) {
        if (ev.type == SDL_QUIT) break;
        if (ev.type != SDL_KEYDOWN) continue;

        SDLKey k = ev.key.keysym.sym;
        if (k == SDLK_UP) {
            selected = (selected > 0) ? (selected - 1) : (total - 1);
            if (selected < scroll) scroll = selected;
            if (selected >= scroll + 9) scroll = selected - 8;
            render_menu(screen, selected, scroll);
        } else if (k == SDLK_DOWN) {
            selected = (selected + 1) % total;
            if (selected < scroll) scroll = selected;
            if (selected >= scroll + 9) scroll = selected - 8;
            render_menu(screen, selected, scroll);
        } else if (k == SDLK_LCTRL || k == SDLK_ESCAPE) {
            running = 0;
        } else if (k == SDLK_SPACE || k == SDLK_RETURN) {
            if (selected == total - 1) {
                running = 0;
            } else {
                g_log_count = 0;
                const char *title = (selected == 0) ? "RUN ALL SCRIPTS" : g_scripts[selected - 1].name;
                if (selected == 0) {
                    if (g_script_count == 0) {
                        log_add_wrapped("No .sh scripts found.");
                    } else {
                        int ok = 0, fail = 0;
                        for (int i = 0; i < g_script_count; i++) {
                            if (run_single_script(screen, &g_scripts[i], title) == 0) ok++;
                            else fail++;
                        }
                        char sum[128];
                        snprintf(sum, sizeof(sum), "SUMMARY: %d OK, %d FAILED", ok, fail);
                        log_add_wrapped("");
                        log_add_wrapped(sum);
                    }
                } else {
                    run_single_script(screen, &g_scripts[selected - 1], title);
                }
                sync();
                show_output_loop(screen, title);
                render_menu(screen, selected, scroll);
            }
        }
    }

    SDL_Quit();
    return 0;
}