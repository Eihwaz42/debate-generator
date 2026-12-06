#include "debate_ui.h"
#include <lvgl.h>
#include "debate_engine.h"
#include <string>
#include "battery.h"

// -----------------------------------------------------------------------------
// UI configuration
// -----------------------------------------------------------------------------

// Custom fonts supporting French accents and special characters.
LV_FONT_DECLARE(debate_font_14);
LV_FONT_DECLARE(debate_font_20);

// Application color palette.
static const lv_color_t COLOR_BG = lv_color_hex(0x17212F);
static const lv_color_t COLOR_GOLD = lv_color_hex(0xBFA16B);
static const lv_color_t COLOR_SURFACE = lv_color_hex(0x344155);
static const lv_color_t COLOR_TEXT = lv_color_hex(0xF8FAFC);

// -----------------------------------------------------------------------------
// UI state
// -----------------------------------------------------------------------------

// References to widgets that need to be accessed or updated.
static lv_obj_t *category_dropdown;
static lv_obj_t *language_button;
static lv_obj_t *question_label;
static lv_obj_t *source_label;
static lv_obj_t *generate_button;
static lv_obj_t *battery_label;

// Current language and displayed question.
static bool is_french = false;
static const Question *current_question = nullptr;

static lv_obj_t *language_label;
static lv_obj_t *generate_label;

// -----------------------------------------------------------------------------
// Question display
// -----------------------------------------------------------------------------

// Refresh the displayed question using the current language.
static void update_question(void)
{
    // Display a welcome message before the first question is generated.
    if (current_question == nullptr)
    {
        lv_label_set_text(question_label,
            is_french ? "Prêt à débattre ?" : "Ready to debate?");

        lv_obj_add_flag(source_label, LV_OBJ_FLAG_HIDDEN);
        return;
    }

    lv_label_set_text(question_label,
        is_french ? current_question->fr : current_question->en);

    // Display the reference only when one is available.
    // Adjust the question position to leave room for the source.
    if (current_question->source[0] != '\0')
    {
        lv_label_set_text(source_label, current_question->source);
        lv_obj_remove_flag(source_label, LV_OBJ_FLAG_HIDDEN);
        lv_obj_align(question_label, LV_ALIGN_CENTER, 0, -8);
    }
    else
    {
        lv_obj_add_flag(source_label, LV_OBJ_FLAG_HIDDEN);
        lv_obj_align(question_label, LV_ALIGN_CENTER, 0, 0);
    }
}

// Generate a question from the currently selected category.
static void on_generate_click(lv_event_t *event)
{
    uint32_t selected = lv_dropdown_get_selected(category_dropdown);

    current_question = generate_question(CATEGORIES[selected].key);

    update_question();
}

// -----------------------------------------------------------------------------
// Header and language management
// -----------------------------------------------------------------------------

static void create_title(lv_obj_t *screen)
{
    lv_obj_t *title = lv_label_create(screen);

    lv_label_set_text(title, "DEBATE GENERATOR");
    lv_obj_set_style_text_color(title, lv_color_hex(0xBFA16B), 0);
    lv_obj_align(title, LV_ALIGN_TOP_LEFT, 16, 15);
}

// Rebuild the translated category list while preserving the selection.
static void update_categories(void)
{
    uint32_t selected = lv_dropdown_get_selected(category_dropdown);
    std::string options;

    // LVGL dropdown options are separated by newline characters.
    for (size_t i = 0; i < CATEGORY_COUNT; i++)
    {
        if (i > 0)
            options += "\n";

        options += is_french ? CATEGORIES[i].fr : CATEGORIES[i].en;
    }

    lv_dropdown_set_options(category_dropdown, options.c_str());
    lv_dropdown_set_selected(category_dropdown, selected);
}

// Switch the interface language without generating a new question.
static void on_language_click(lv_event_t *event)
{
    is_french = !is_french;

    lv_label_set_text(language_label,
        is_french ? "FR" : "EN");

    lv_label_set_text(generate_label,
        is_french ? "Nouvelle question" : "New question");

    update_categories();
    update_question();
}

static void create_category_dropdown(lv_obj_t *screen)
{
    category_dropdown = lv_dropdown_create(screen);
    lv_dropdown_set_symbol(category_dropdown, "v");

    update_categories();

    lv_obj_set_size(category_dropdown, 210, 34);
    lv_obj_align(category_dropdown, LV_ALIGN_TOP_RIGHT, -80, 8);

    // Apply the custom font to both the dropdown and its expanded list.
    lv_obj_set_style_text_font(category_dropdown, &debate_font_14, 0);

    lv_obj_t *list = lv_dropdown_get_list(category_dropdown);
    lv_obj_set_style_text_font(list, &debate_font_14, 0);
}

static void create_language_button(lv_obj_t *screen)
{
    language_button = lv_button_create(screen);

    lv_obj_set_size(language_button, 52, 34);
    lv_obj_align(language_button, LV_ALIGN_TOP_RIGHT, -16, 8);

    language_label = lv_label_create(language_button);
    lv_label_set_text(language_label, "EN");
    lv_obj_center(language_label);

    lv_obj_add_event_cb(language_button,
        on_language_click, LV_EVENT_CLICKED, nullptr);
}

// -----------------------------------------------------------------------------
// Main content widgets
// -----------------------------------------------------------------------------

static void create_question_label(lv_obj_t *screen)
{
    question_label = lv_label_create(screen);

    lv_obj_set_style_text_font(question_label, &debate_font_20, 0);

    // Allow long questions to wrap across multiple lines.
    lv_obj_set_width(question_label, 608);
    lv_label_set_long_mode(question_label, LV_LABEL_LONG_WRAP);

    lv_obj_set_style_text_align(question_label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_color(question_label, lv_color_hex(0xF8FAFC), 0);

    lv_label_set_text(question_label, "Ready to debate?");
    lv_obj_align(question_label, LV_ALIGN_CENTER, 0, 0);
}

static void create_source_label(lv_obj_t *screen)
{
    source_label = lv_label_create(screen);

    lv_obj_set_width(source_label, 608);
    lv_obj_set_style_text_font(source_label, &debate_font_14, 0);
    lv_obj_set_style_text_color(source_label, COLOR_GOLD, 0);
    lv_obj_set_style_text_align(source_label, LV_TEXT_ALIGN_CENTER, 0);

    // Truncate long references to keep them on a single line.
    lv_label_set_long_mode(source_label, LV_LABEL_LONG_DOT);
    lv_label_set_text(source_label, "");

    // Keep the source hidden until a referenced question is displayed.
    lv_obj_align(source_label, LV_ALIGN_BOTTOM_MID, 0, -50);
    lv_obj_add_flag(source_label, LV_OBJ_FLAG_HIDDEN);
}

static void create_generate_button(lv_obj_t *screen)
{
    generate_button = lv_button_create(screen);

    lv_obj_set_size(generate_button, 240, 35);
    lv_obj_align(generate_button, LV_ALIGN_BOTTOM_MID, 0, -12);

    lv_obj_set_style_bg_color(generate_button,
        lv_color_hex(0xBFA16B), 0);

    generate_label = lv_label_create(generate_button);
    lv_label_set_text(generate_label, "New question");
    lv_obj_set_style_text_color(generate_label,
        lv_color_hex(0x17212F), 0);
    lv_obj_center(generate_label);

    lv_obj_add_event_cb(generate_button,
        on_generate_click, LV_EVENT_CLICKED, nullptr);
}

// -----------------------------------------------------------------------------
// Visual theme
// -----------------------------------------------------------------------------

static void apply_theme(void)
{
    lv_obj_t *screen = lv_screen_active();

    lv_obj_set_style_bg_color(screen, COLOR_BG, 0);

    lv_obj_t *controls[] = {
        category_dropdown,
        language_button,
        generate_button
    };

    // Apply a consistent base style to all interactive controls.
    for (lv_obj_t *obj : controls)
    {
        lv_obj_set_style_radius(obj, 6, 0);
        lv_obj_set_style_border_width(obj, 0, 0);
        lv_obj_set_style_shadow_width(obj, 0, 0);
        lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(obj, COLOR_SURFACE, 0);
        lv_obj_set_style_text_color(obj, COLOR_TEXT, 0);
    }

    // Highlight the primary action and language indicator.
    lv_obj_set_style_bg_color(generate_button, COLOR_GOLD, 0);
    lv_obj_set_style_text_color(generate_label, COLOR_BG, 0);
    lv_obj_set_style_text_color(language_label, COLOR_GOLD, 0);

    // Style the expanded category list.
    lv_obj_t *list = lv_dropdown_get_list(category_dropdown);

    lv_obj_set_style_bg_color(list, COLOR_SURFACE, 0);
    lv_obj_set_style_text_color(list, COLOR_TEXT, 0);
    lv_obj_set_style_border_width(list, 0, 0);

    // Highlight the selected category.
    lv_obj_set_style_bg_color(list, COLOR_GOLD,
        LV_PART_SELECTED);
    lv_obj_set_style_text_color(list, COLOR_BG,
        LV_PART_SELECTED);
}

// -----------------------------------------------------------------------------
// Battery indicator
// -----------------------------------------------------------------------------

// Refresh the estimated battery level and its visual indicator.
static void update_battery(lv_timer_t *timer)
{
    int percentage = battery_get_percentage();
    const char *symbol;

    // Select one of the five built-in LVGL battery icons.
    if (percentage >= 90)
        symbol = LV_SYMBOL_BATTERY_FULL;
    else if (percentage >= 65)
        symbol = LV_SYMBOL_BATTERY_3;
    else if (percentage >= 40)
        symbol = LV_SYMBOL_BATTERY_2;
    else if (percentage >= 15)
        symbol = LV_SYMBOL_BATTERY_1;
    else
        symbol = LV_SYMBOL_BATTERY_EMPTY;

    lv_label_set_text_fmt(battery_label, "%s %d%%",
        symbol, percentage);

    // Use red to indicate a low battery level.
    lv_obj_set_style_text_color(battery_label,
        percentage <= 15 ? lv_color_hex(0xEF4444) : COLOR_GOLD, 0);
}

static void create_battery_indicator(lv_obj_t *screen)
{
    battery_label = lv_label_create(screen);

    // Use the built-in font because custom fonts lack battery symbols.
    lv_obj_set_style_text_font(battery_label,
        &lv_font_montserrat_14, 0);

    lv_obj_align(battery_label, LV_ALIGN_TOP_LEFT, 200, 15);

    // Display the initial level immediately, then refresh every 30 seconds.
    update_battery(nullptr);
    lv_timer_create(update_battery, 30000, nullptr);
}

// -----------------------------------------------------------------------------
// UI initialization
// -----------------------------------------------------------------------------

// Build the application interface on the active LVGL screen.
void debate_ui_init(void)
{
    lv_obj_t *screen = lv_screen_active();

    lv_obj_set_style_text_font(screen, &debate_font_14, 0);

    // Use a fixed layout without screen scrolling.
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x17212F), 0);
    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

    create_title(screen);
    create_battery_indicator(screen);
    create_category_dropdown(screen);
    create_language_button(screen);
    create_question_label(screen);
    create_source_label(screen);
    create_generate_button(screen);

    // Apply the final theme once all widgets have been created.
    apply_theme();
}