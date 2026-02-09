import numpy as np
import matplotlib.pyplot as plt

def read_thermal_data(file_path):
    data = []
    max_length = 0
    with open(file_path, 'r') as file:
        for line in file:
            values = line.strip().split(',')
            # Skip the first two values (index and timestamp) and ignore the last semicolon
            row = [float(value) for value in values[2:] if value and value != ';']
            data.append(row)
            if len(row) > max_length:
                max_length = len(row)

    # Pad rows with NaN to ensure all rows have the same length
    for row in data:
        row.extend([np.nan] * (max_length - len(row)))

    return np.array(data)

def create_thermal_image(data):
    plt.imshow(data, cmap='hot', interpolation='nearest')
    plt.colorbar()
    plt.title('Thermal Image')
    plt.show()

if __name__ == "__main__":
    file_path = 'small_datalog.txt'
    thermal_data = read_thermal_data(file_path)
    create_thermal_image(thermal_data)