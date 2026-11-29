import random
import json

with open("data/questions.json", "r") as file:
    questions = json.load(file)


def generate_question(category):
    if category == "All":
        all_questions = []

        for question_list in questions.values():
            all_questions.extend(question_list)

        return random.choice(all_questions)

    return random.choice(questions[category])


while True:
    print("\nAvailable categories:")
    print("All")

    for category in questions:
        print(category)

    command = input("\nChoose a category or 'q' to quit: ")

    if command == "q":
        break

    if command == "All" or command in questions:
        print(generate_question(command))
    else:
        print("Invalid category")