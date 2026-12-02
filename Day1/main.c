#include <glib.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <gio/gio.h>

static const char *path = "../input.txt";

struct AppData {
    uint64_t highest_values[3];
    uint64_t highest_counts[3];

    uint64_t lowest_values[3];
    uint64_t lowest_counts[3];

    uint64_t total;
};
typedef struct AppData AppData_t;
#define AppData(a) (((AppData_t *)((a))))

static gint intptr_cmp (const gconstpointer a, const gconstpointer b) {
    return (gint)(((intptr_t)a) - ((intptr_t)b));
}

static gboolean intptr_sort (void *tree_key, void *tree_value, void *data) {
    const uint64_t value = (uint64_t)tree_key;
    const uint64_t count = (uint64_t)tree_value;

    AppData_t *appdata = AppData(data);
    appdata->total += count;

    for (int k = 0; k < 3; ++k) {
        if (count > appdata->highest_counts[k]) {
            for (int j = 2; j > k; --j) {
                appdata->highest_counts[j] = appdata->highest_counts[j - 1];
                appdata->highest_values[j] = appdata->highest_values[j - 1];
            }
            appdata->highest_counts[k] = count;
            appdata->highest_values[k] = value;
            break;
        }
    }

    for (int k = 0; k < 3; ++k) {
        if (count < appdata->lowest_counts[k]) {
            for (int j = 2; j > k; --j) {
                appdata->lowest_counts[j] = appdata->lowest_counts[j - 1];
                appdata->lowest_values[j] = appdata->lowest_values[j - 1];
            }
            appdata->lowest_counts[k] = count;
            appdata->lowest_values[k] = value;
            break;
        }
    }

    g_printerr("%" PRIuPTR ": %" PRIuPTR, (uintptr_t)tree_key, (uintptr_t)tree_value);
    for (int k = 0; k < 3; ++k)
        g_printerr("  [%d]: %" PRIu64 ",%" PRIu64, k, appdata->highest_values[k], appdata->highest_counts[k]);
    for (int k = 0; k < 3; ++k)
        g_printerr("  [%d]: %" PRIu64 ",%" PRIu64, k, appdata->lowest_values[k], appdata->lowest_counts[k]);
    g_printerr("\n");

    return false;
}

int main(int argc, char *argv[]) {
    GFile *file = g_file_new_for_path(path);
    GError *error = NULL;
    GFileInputStream *base_stream = g_file_read(file, NULL, &error);
    if (!base_stream) {
        g_printerr("Error opening file: %s\n", error->message);
        return 1;
    }

    GTree *counters = g_tree_new(intptr_cmp);

    GDataInputStream *data_stream = g_data_input_stream_new(G_INPUT_STREAM(base_stream));
    char *line = NULL;
    gsize length = 0;

    while ((line = g_data_input_stream_read_line(data_stream, &length, NULL, &error)) != NULL) {
        char *last = NULL;
        const uint64_t v = g_ascii_strtoll(line, &last, 10);
        if (last != line) {
            void *key = (gpointer) v;
            const gconstpointer count_ptr = g_tree_lookup(counters, key);
            uintptr_t count = (uintptr_t) count_ptr;
            count += 1;
            g_tree_replace(counters, key, (gpointer) count);
        } else {
            g_printerr("Failed to parse line <%s>\n", line);
        }
        g_free(line);
    }

    if (error) {
        g_printerr("Error reading line: %s\n", error->message);
    }

    g_object_unref(data_stream);
    g_object_unref(base_stream);
    g_object_unref(file);

    AppData_t appdata = {0};
    for (int k = 0; k < 3; ++k)
        appdata.lowest_counts[k] = UINT64_MAX;

    g_tree_foreach(counters, intptr_sort, &appdata);

    g_tree_destroy(counters);

    for (int k = 0; k < 3; ++k)
        g_printerr("Highs: %d: %" PRIu64 ", %" PRIu64 "\n", k, appdata.highest_values[k], appdata.highest_counts[k]);

    for (int k = 0; k < 3; ++k)
        g_printerr("Lows: %d: %" PRIu64 ", %" PRIu64 "\n", k, appdata.lowest_values[k], appdata.lowest_counts[k]);

    const uint64_t high_result = appdata.highest_values[0] * appdata.highest_values[1] * appdata.highest_values[2];
    g_printerr("High Result: %" PRIu64 "\n", high_result);
    // Should be 128108430

    const uint64_t low_result = appdata.lowest_values[0] * appdata.lowest_values[1] * appdata.lowest_values[2];
    g_printerr("High Result: %" PRIu64 "\n", low_result);

    g_printerr("Total Values Processed: %" PRIu64 "\n", appdata.total);
}
