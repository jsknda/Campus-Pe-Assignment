# network_scanner.py
# Scans a list of ports on a target IP and reports their status.

import socket
import time

def scan_port(ip, port, timeout=1):
    """
    Try to connect to a given IP and port.
    Returns True if the port is open, False if closed.
    """
    try:
        # Create a TCP socket
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.settimeout(timeout)  # Wait max 1 second per port

        result = sock.connect_ex((ip, port))  # 0 means connection successful
        sock.close()

        if result == 0:
            return True  # Port is OPEN
        else:
            return False  # Port is CLOSED

    except socket.error:
        return False  # If any error, treat as closed


def main():
    print("==============================")
    print("       Network Port Scanner   ")
    print("==============================")

    target_ip = input("Enter target IP address: ").strip()

    ports_input = input("Enter ports to scan (comma-separated, e.g. 22,80,443): ").strip()
    
    # Parse the port list
    try:
        ports = [int(p.strip()) for p in ports_input.split(",")]
    except ValueError:
        print("Invalid port list. Please enter numbers separated by commas.")
        return

    output_file = "scan_results.txt"
    results = []

    print(f"\nScanning {target_ip} ...\n")
    start_time = time.time()

    for port in ports:
        is_open = scan_port(target_ip, port)
        status = "OPEN" if is_open else "CLOSED"
        line = f"Port {port:5d} : {status}"
        print(line)
        results.append(line)

    end_time = time.time()
    duration = round(end_time - start_time, 2)

    summary = f"\nScan Duration : {duration} seconds"
    print(summary)

    # Save results to file
    with open(output_file, "w") as f:
        f.write(f"Scan Results for {target_ip}\n")
        f.write("=" * 30 + "\n")
        for line in results:
            f.write(line + "\n")
        f.write(summary + "\n")

    print(f"Results saved to: {output_file}")


if __name__ == "__main__":
    main()
