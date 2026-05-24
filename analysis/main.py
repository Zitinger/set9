import csv
import os
from collections import defaultdict

import matplotlib.pyplot as plt

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
ROOT_DIR = os.path.dirname(SCRIPT_DIR)

RESULTS_FILE = os.path.join(ROOT_DIR, 'results', 'results.csv')
AVERAGE_FILE = os.path.join(ROOT_DIR, 'results', 'average_results.csv')
PLOTS_DIR = os.path.join(ROOT_DIR, 'plots')

DATASET_TITLES = {
  'random': 'random',
  'reversed': 'reversed',
  'almost_sorted': 'almost sorted'
}


def read_rows():
  rows = []

  with open(RESULTS_FILE, 'r', encoding='utf-8') as file:
    reader = csv.DictReader(file)

    for row in reader:
      rows.append({
        'dataset_type': row['dataset_type'],
        'string_length': int(row['string_length']),
        'n': int(row['n']),
        'algorithm': row['algorithm'],
        'time_ms': float(row['time_ms']),
        'char_operations': int(row['char_operations'])
      })

  return rows


def average(values):
  return sum(values) / len(values)


def prepare_rows(rows):
  groups = defaultdict(list)

  for row in rows:
    key = (row['dataset_type'], row['string_length'], row['n'], row['algorithm'])
    groups[key].append(row)

  result = []

  for key in groups:
    dataset_type, string_length, n, algorithm = key
    values = groups[key]

    times = [row['time_ms'] for row in values]
    operations = [row['char_operations'] for row in values]

    result.append({
      'dataset_type': dataset_type,
      'string_length': string_length,
      'n': n,
      'algorithm': algorithm,
      'time_ms': average(times),
      'char_operations': average(operations),
      'repeats': len(values)
    })

  result.sort(key=lambda row: (row['dataset_type'], row['string_length'], row['n'], row['algorithm']))
  return result


def save_average_rows(rows):
  with open(AVERAGE_FILE, 'w', encoding='utf-8', newline='') as file:
    fieldnames = ['dataset_type', 'string_length', 'n', 'algorithm', 'repeats', 'time_ms', 'char_operations']
    writer = csv.DictWriter(file, fieldnames=fieldnames)
    writer.writeheader()

    for row in rows:
      writer.writerow(row)


def make_plot(rows, metric, title, ylabel, file_name):
  os.makedirs(PLOTS_DIR, exist_ok=True)

  dataset_types = ['random', 'reversed', 'almost_sorted']
  length = 100

  filtered_rows = []

  for row in rows:
    if row['string_length'] == length:
      filtered_rows.append(row)

  algorithms = sorted(set(row['algorithm'] for row in filtered_rows))

  figure, axes = plt.subplots(1, 3, figsize=(16, 5), sharey=True)

  for index, dataset_type in enumerate(dataset_types):
    axis = axes[index]

    for algorithm in algorithms:
      selected = []

      for row in filtered_rows:
        if row['dataset_type'] == dataset_type and row['algorithm'] == algorithm:
          selected.append(row)

      selected.sort(key=lambda row: row['n'])

      x_values = [row['n'] for row in selected]
      y_values = [row[metric] for row in selected]

      axis.plot(x_values, y_values, marker='o', markersize=3, label=algorithm)

    axis.set_title(DATASET_TITLES[dataset_type])
    axis.set_xlabel('Number of strings')
    axis.grid(True)

  axes[0].set_ylabel(ylabel)
  axes[2].legend(fontsize=8, loc='upper left', bbox_to_anchor=(1.02, 1))
  figure.suptitle(title)
  figure.tight_layout()
  figure.savefig(os.path.join(PLOTS_DIR, file_name), dpi=200)
  plt.close(figure)


def main():
  rows = read_rows()
  rows = prepare_rows(rows)
  save_average_rows(rows)

  make_plot(rows, 'time_ms', 'Average time, length = 100', 'Average time, ms', 'time_len_100.png')
  make_plot(rows, 'char_operations', 'Average character operations, length = 100', 'Average character operations', 'operations_len_100.png')


if __name__ == '__main__':
  main()
