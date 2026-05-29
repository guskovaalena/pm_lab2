import pandas as pd
import matplotlib.pyplot as plt
import os

def main():
    # Путь к файлу с данными (корень проекта)
    script_dir = os.path.dirname(os.path.abspath(__file__))
    project_root = os.path.dirname(script_dir)
    timing_file = os.path.join(project_root, "timing_data.csv")
    
    if not os.path.exists(timing_file):
        print("Ошибка: timing_data.csv не найден. Сначала запустите C++ программу.")
        return
    
    df = pd.read_csv(timing_file)
    plt.figure(figsize=(10, 6))
    methods = df['method'].unique()
    for method in methods:
        data = df[df['method'] == method].sort_values('size')
        plt.plot(data['size'], data['time_ms'], marker='o', label=method)
    
    plt.xlabel('Размер массива (количество студентов)')
    plt.ylabel('Время поиска (мс)')
    plt.title('Сравнение времени поиска по ФИО')
    plt.legend()
    plt.grid(True)
    plt.yscale('log')  
    plt.tight_layout()
    
    output_plot = os.path.join(project_root, "search_plot.png")
    plt.savefig(output_plot, dpi=150)
    print(f"График сохранён как {output_plot}")

if __name__ == "__main__":
    main()