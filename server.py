# server.py
import socket

def start_server():
    # Definim IP-ul local și portul (trebuie să fie IDENTICE cu cele din C++)
    HOST = '127.0.0.1'
    PORT = 8080

    # Creăm un socket TCP/IP
    # AF_INET = IPv4, SOCK_STREAM = TCP
    server_socket = socket.socket(socket.AF_INET, socket.socketKind.SOCK_STREAM if hasattr(socket, 'socketKind') else socket.SOCK_STREAM)
    
    # Rezolvă eroarea "Address already in use" dacă repornim serverul rapid
    server_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)

    # Legăm socket-ul de IP și Port
    server_socket.bind((HOST, PORT))
    
    # Punem serverul în modul de ascultare (acceptă conexiuni)
    server_socket.listen(1)
    print(f"[SERVER] Serverul NLP a pornit pe {HOST}:{PORT}")
    print("[SERVER] Se așteaptă conexiunea de la Firewall-ul C++...")

    # Acceptăm conexiunea de la clientul C++
    client_socket, client_address = server_socket.accept()
    print(f"[SERVER] Conexiune stabilită cu succes de la: {client_address}")

    # Buffer pentru a acumula datele primite
    buffer = ""

    try:
        while True:
            # Citim datele primite prin rețea (pachete de maximum 1024 bytes)
            data = client_socket.recv(1024)
            if not data:
                # Dacă nu mai primim date, înseamnă că programul C++ s-a închis
                print("[SERVER] Clientul C++ a închis conexiunea.")
                break

            # Decodificăm datele binare în string (text)
            buffer += data.decode('utf-8')

            # Deoarece C++ trimite mesajele terminate cu '\n', le separăm aici
            while '\n' in buffer:
                line, buffer = buffer.split('\n', 1)
                if line.strip():
                    print(f"[RECEPȚIONAT] Mesaj safe primit din C++: \"{line}\"")
                    print("           -> [URMĂTORUL PAS]: Trimitem textul către Modelul NLP...")
                    print("-" * 50)

    except Exception as e:
        print(f"[EROARE SERVER] A apărut o problemă: {e}")
    finally:
        # Închidem socket-urile curat la final
        client_socket.close()
        server_socket.close()
        print("[SERVER] Resurse eliberate. Server oprit.")

if __name__ == "__main__":
    start_server()