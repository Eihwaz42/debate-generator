#include "debate_engine.h"
#include <Arduino.h>
#include <string.h>

// Shared question history across all categories.
static bool used_questions[QUESTION_COUNT] = {};

// Last generated question for each category.
static const Question *last_questions[CATEGORY_COUNT] = {};

// Check whether a question belongs to the requested category.
// "All" includes questions from every category.
static bool matches_category(size_t index, const char *category)
{
    return strcmp(category, "All") == 0
        || strcmp(QUESTIONS[index].category, category) == 0;
}

// Return the category index, or -1 if the category is unknown.
static int get_category_index(const char *category)
{
    for (size_t i = 0; i < CATEGORY_COUNT; i++)
    {
        if (strcmp(CATEGORIES[i].key, category) == 0)
            return i;
    }
    return -1;
}

// Collect the indices of unused questions in the requested category.
static size_t get_unused_questions(
    const char *category, size_t *indices)
{
    size_t count = 0;

    for (size_t i = 0; i < QUESTION_COUNT; i++)
    {
        if (matches_category(i, category) && !used_questions[i])
            indices[count++] = i;
    }
    return count;
}

// Clear the history of the requested category.
// Selecting "All" resets the entire question history.
static void reset_category_history(const char *category)
{
    for (size_t i = 0; i < QUESTION_COUNT; i++)
    {
        if (matches_category(i, category))
            used_questions[i] = false;
    }
}

// Generate a random question while minimizing repetitions.
const Question *generate_question(const char *category)
{
    int category_index = get_category_index(category);

    if (category_index == -1)
        return nullptr;

    size_t indices[QUESTION_COUNT];
    size_t count = get_unused_questions(category, indices);

    // Start a new cycle once all questions in the category are used.
    if (count == 0)
    {
        reset_category_history(category);
        count = get_unused_questions(category, indices);
    }

    if (count == 0)
        return nullptr;

    const Question *last = last_questions[category_index];

    // Prevent immediate repetitions when another question is available.
    if (last != nullptr && count > 1)
    {
        for (size_t i = 0; i < count; i++)
        {
            if (&QUESTIONS[indices[i]] == last)
            {
                // Remove the previous question without shifting the array.
                indices[i] = indices[count - 1];
                count--;
                break;
            }
        }
    }

    // Randomly select one of the remaining candidates.
    size_t selected = indices[random(count)];

    used_questions[selected] = true;

    const Question *question = &QUESTIONS[selected];

    // Update the last question for "All" (category index 0).
    last_questions[0] = question;

    // Also update its original category to prevent immediate
    // repetitions when switching between categories.
    int original_category = get_category_index(question->category);

    if (original_category != -1)
        last_questions[original_category] = question;

    return question;
}