#include <glib.h>
#include <stdbool.h>
#include <gio/gio.h>

static const char *path = "../input.txt";

// roygbv

int main() {
    GFile *input = g_file_new_for_path(path);

    GError *error = NULL;
    GFileInputStream *base_stream = g_file_read(input, NULL, &error);
    if (!base_stream) {
        g_printerr("Error opening file (%s)\n", error->message);
        g_error_free(error);
        return 1;
    }

    GDataInputStream *stream = g_data_input_stream_new(G_INPUT_STREAM(base_stream));

    int totals[6] = {0};

    int cycles = 0;
    int adv = 1;
    bool loop = true;
    while (loop) {
        int new_adv = 0;
        const guchar ch = g_data_input_stream_read_byte(stream, NULL, NULL);
        switch (ch) {
            case '\0':
                loop = false;
                break;
            case 'r':
                new_adv = 1;
                totals[0] += 1;
                break;
            case 'o':
                new_adv = 2;
                totals[5] += 1;
                break;
            case 'y':
                new_adv = 3;
                totals[4] += 1;
                break;
            case 'g':
                new_adv = 4;
                totals[3] += 1;
                break;
            case 'b':
                new_adv = 5;
                totals[2] += 1;
                break;
            case 'v':
                new_adv = 6;
                totals[1] += 1;
                break;
            case '\r':
            case '\n':
                break;
            default:
                g_printerr("Unknown <%c>\n", ch);
                break;
        }

        if (new_adv > 0) {
            if (new_adv <= adv) {
                cycles += 1;
            }
            adv = new_adv;
        }
    }

    // 3577
    g_printerr("Advanced %d spaces\n", (cycles * 6) + adv - 1);

    int total = 0;
    total += totals[0] * 6;
    for (int k = 1; k < 6; ++k)
        total += ((totals[k] - 1) * 6) + 5;

    // 5947
    g_printerr("Re-arranged total: %d spaces\n", total);

    g_object_unref(stream);
    g_object_unref(base_stream);
    g_object_unref(input);

    return 0;
}
