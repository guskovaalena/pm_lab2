import csv
import os
import random

def generate_students_csv():

    # Количество строк 
    while True:
        try:
            n = int(input("Введите количество строк (целое положительное число): "))
            if n > 0:
                break
            else:
                print("Число должно быть больше 0")
        except ValueError:
            print("Ошибка: введите целое число.")

    surnames = [
        "Smith", "Johnson", "Williams", "Brown", "Jones", "Garcia", "Miller",
        "Davis", "Rodriguez", "Martinez", "Hernandez", "Lopez", "Gonzalez",
        "Wilson", "Anderson", "Solis", "Skavo", "Moore", "Delfino", "Hodge"
    ]
    names = [
        "James", "Mary", "John", "Patricia", "Robert", "Jennifer", "Michael",
        "Linda", "William", "Elizabeth", "David", "Barbara", "Richard", "Susan",
        "Joseph", "Jessica", "Thomas", "Sarah", "Charles", "Karen"
    ]
    faculties = [
        "Computer Science", "Physics", "Mathematics", "Biology", "Chemistry",
        "Engineering", "Economics", "Philosophy", "History", "Philology"
    ]

    # Папка data
    script_dir = os.path.dirname(os.path.abspath(__file__))
    project_root = os.path.dirname(script_dir)  
    data_dir = os.path.join(project_root, "data")
    os.makedirs(data_dir, exist_ok=True)

    # Номер будущего файла
    existing_files = [f for f in os.listdir(data_dir) if f.endswith(".csv")]
    next_index = len(existing_files) + 1

    # Имя будущего файла
    filename = f"{n}_{next_index}_data.csv"
    filepath = os.path.join(data_dir, filename)

    with open(filepath, "w", newline="", encoding="utf-8") as csvfile:
        writer = csv.writer(csvfile, quoting=csv.QUOTE_MINIMAL)

        for _ in range(n):
            # ФИ: случайная фамилия + случайное имя
            full_name = f"{random.choice(names)} {random.choice(surnames)}"

            # Факультет
            faculty = random.choice(faculties)

            # Номер группы: год поступления + номер от 1 до 3
            base = random.choice([20, 21, 22, 23, 24, 25])
            suffix = random.randint(1, 3)
            group = base * 10 + suffix 

            # Средний балл: в основном от 4 до 8
            r = random.random()
            if r < 0.8:        # 80% от 4 до 8
                score = random.uniform(4.0, 8.0)
            elif r < 0.9:      # 10% от 0 до 4
                score = random.uniform(0.0, 4.0)
            else:              # 10% от 9 до 10
                score = random.uniform(8.0, 10.0)
            score = round(score, 4)

            writer.writerow([full_name, faculty, group, score])

    print(f"Файл успешно создан: {filepath}, количество записей {n}")

if __name__ == "__main__":
    generate_students_csv()