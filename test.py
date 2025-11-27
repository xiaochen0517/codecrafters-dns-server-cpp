#!/usr/bin/env python3
import socket
import struct

def build_compressed_dns_query():
    """
    构造一个包含压缩指针的 DNS 请求（多 Question 场景）
    查询: www.example.com 和 mail.example. com（共享 example.com 后缀）
    """
    # DNS Header
    tx_id = 0x1234
    flags = 0x0100      # 标准查询, RD=1
    qd_count = 2        # 2 个问题
    an_count = 0
    ns_count = 0
    ar_count = 0
    
    header = struct.pack('>HHHHHH', tx_id, flags, qd_count, an_count, ns_count, ar_count)
    
    # Question 1: www.example. com (无压缩，完整编码)
    # 偏移量: header=12字节, \x03www 从 offset=12 开始
    #         \x07example 从 offset=16 开始
    q1_name = b'\x03www\x07example\x03com\x00'
    q1_type = struct.pack('>H', 1)   # A 记录
    q1_class = struct. pack('>H', 1)  # IN
    
    # Question 2: mail. example.com (使用压缩指针)
    # \x07example 在 offset=16，使用指针 0xC010 指向它
    q2_name = b'\x04mail\xc0\x10'    # mail + 指针指向 offset=16 (example.com)
    q2_type = struct.pack('>H', 1)
    q2_class = struct.pack('>H', 1)
    
    packet = header + q1_name + q1_type + q1_class + q2_name + q2_type + q2_class
    return packet

def send_dns_query(server_ip, server_port, packet):
    """发送 UDP DNS 请求"""
    sock = socket.socket(socket.AF_INET, socket. SOCK_DGRAM)
    sock. settimeout(5)
    
    print(f"[*] 发送到 {server_ip}:{server_port}")
    print(f"[*] 报文长度: {len(packet)} 字节")
    print(f"[*] 报文内容: {packet.hex()}")
    
    sock.sendto(packet, (server_ip, server_port))
    
    try:
        response, addr = sock.recvfrom(512)
        print(f"[+] 收到响应: {len(response)} 字节")
        print(f"[+] 响应内容: {response. hex()}")
    except socket.timeout:
        print("[-] 请求超时")
    finally:
        sock. close()

if __name__ == '__main__':
    import sys
    server = sys.argv[1] if len(sys. argv) > 1 else '127.0.0.1'
    port = int(sys.argv[2]) if len(sys. argv) > 2 else 2053
    
    packet = build_compressed_dns_query()
    send_dns_query(server, port, packet)
