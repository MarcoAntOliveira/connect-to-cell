import socket

esp_ip = "192.168.4.1"  # IP padrão de ESP em modo AP
port = 12345

with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
    s.connect((esp_ip, port))
    s.sendall(b"comando_local\n")
    resposta = s.recv(1024)
    print("Resposta do ESP:", resposta.decode())
