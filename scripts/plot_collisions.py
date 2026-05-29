import pandas as pd
import matplotlib.pyplot as plt
import os

def main():
    script_dir = os.path.dirname(os.path.abspath(__file__))
    project_root = os.path.dirname(script_dir)
    coll_file = os.path.join(project_root, "collisions_data.csv")
    
    if not os.path.exists(coll_file):
        print("Файл collisions_data.csv не найден. Запустите C++ программу.")
        return
    
    df = pd.read_csv(coll_file)
    plt.figure(figsize=(8,5))
    plt.plot(df['size'], df['collisions'], marker='o', linestyle='-')
    plt.xlabel('Размер массива')
    plt.ylabel('Количество коллизий')
    plt.title('Зависимость коллизий хэш-функции от размера данных')
    plt.grid(True)
    plt.tight_layout()
    
    out_img = os.path.join(project_root, "collisions_plot.png")
    plt.savefig(out_img, dpi=150)
    print(f"График коллизий сохранён как {out_img}")

if __name__ == "__main__":
    main()