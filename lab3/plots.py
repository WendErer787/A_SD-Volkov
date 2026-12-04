import numpy as np
import pandas as pd
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

df = pd.read_csv('results.csv', sep=r'\s+', encoding='utf-16')

df['Type'] = df['Type'].str.strip()
df['Algorithm'] = df['Algorithm'].str.strip()
for col in ('Comparisons', 'Copies', 'Size'):
    df[col] = pd.to_numeric(df[col], errors='coerce')

algorithms = ['BubbleSort', 'CombSort', 'HeapSort']
colors = {'BubbleSort': 'tab:red', 'CombSort': 'tab:blue', 'HeapSort': 'tab:green'}

theory_by_type = {
    'Random': {
        'BubbleSort': lambda n: n**2,
        'CombSort':   lambda n: n * np.log2(n),
        'HeapSort':   lambda n: n * np.log2(n),
    },
    'Reversed': {
        'BubbleSort': lambda n: n**2,
        'CombSort':   lambda n: n * np.log2(n),
        'HeapSort':   lambda n: n * np.log2(n),
    },
    'Sorted': {
        'BubbleSort': lambda n: n,
        'CombSort':   lambda n: n * np.log2(n),
        'HeapSort':   lambda n: n * np.log2(n),
    }
}

for sort_type in ('Random', 'Sorted', 'Reversed'):
    fig, axes = plt.subplots(1, 2, figsize=(15, 6))
    
    for algo in algorithms:
        sub = df[(df['Algorithm'] == algo) & (df['Type'] == sort_type)].sort_values('Size')
        n = sub['Size'].to_numpy(dtype=float)
        comp = sub['Comparisons'].to_numpy(dtype=float)
        copy = sub['Copies'].to_numpy(dtype=float)

        axes[0].plot(n, comp, 'o-', color=colors[algo], label=f'{algo} (факт)', markersize=5)

        axes[1].plot(n, copy, 'o-', color=colors[algo], label=algo, markersize=5)

        func = theory_by_type[sort_type][algo]
        scale = comp[-1] / func(n[-1])
        axes[0].plot(n, scale * func(n), '--', color=colors[algo], alpha=0.5, label=f'{algo} (теория)')

    axes[0].set_title(f'Comparisons — {sort_type}')
    axes[1].set_title(f'Copies — {sort_type}')

    for idx, ax in enumerate(axes):
        ax.set_xlabel('n (размер массива/списка)')
        ax.set_ylabel('Количество операций (log шкала)')
        if not (sort_type == 'Sorted' and idx == 1):
            ax.set_yscale('log')
        ax.grid(True, which="both", linestyle='--', alpha=0.6)
        ax.legend()

    fig.suptitle(f'{sort_type} input', fontsize=14)
    fig.tight_layout()
    fig.savefig(f'{sort_type.lower()}_fixed.png', dpi=150)
    plt.close(fig)

print('Готово: random_fixed.png, sorted_fixed.png, reversed_fixed.png')
