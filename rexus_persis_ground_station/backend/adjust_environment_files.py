import socket

def get_current_ip():
    hostname = socket.gethostname()
    ip_address = socket.gethostbyname(hostname)
    return ip_address

def update_env_file(ip_address):
    env_file_path = '../frontend/.env'
    new_url = f'REACT_APP_BACKEND_URL=http://{ip_address}:8085'

    with open(env_file_path, 'r') as file:
        lines = file.readlines()

    with open(env_file_path, 'w') as file:
        for line in lines:
            if line.startswith('REACT_APP_BACKEND_URL'):
                file.write(new_url + '\n')
            else:
                file.write(line)

def adjust_environment_files():
    current_ip = get_current_ip()
    update_env_file(current_ip)
    print('Environment file updated successfully')
    print(f'Backend URL: http://{current_ip}:8085')