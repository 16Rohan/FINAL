from pathlib import Path

TOPICS = [
    ("TCP Iterative", ["ITCPServer.c", "TCPClient.c"]),
    ("TCP Concurrent", ["CTCPServer.c", "TCPClient.c"]),
    ("UDP Iterative", ["IUDPServer.c", "UDPClient.c"]),
    ("UDP Concurrent", ["CUDPServer.c", "UDPClient.c"]),
    ("Byte Count TCP", ["ByteCountTCPServer.c", "ByteCountTCPClient.c"]),
    ("Byte Count UDP", ["ByteCountUDPServer.c", "ByteCountUDPClient.c"]),
    ("Byte Stuffing TCP", ["ByteStuffTCPServer.c", "ByteStuffTCPClient.c"]),
    ("Byte Stuffing UDP", ["ByteStuffUDPServer.c", "ByteStuffUDPClient.c"]),
    ("Bit Stuffing TCP", ["BitStuffTCPServer.c", "BitStuffTCPClient.c"]),
    ("Bit Stuffing UDP", ["BitStuffUDPServer.c", "BitStuffUDPClient.c"]),
    ("CRC TCP", ["CRCTCPServer.c", "CRCTCPClient.c"]),
    ("CRC UDP", ["CRCUDPServer.c", "CRCUDPClient.c"]),
    ("Go-Back-N TCP", ["GoBackNTCPServer.c", "GoBackNTCPClient.c"]),
    ("Go-Back-N UDP", ["GoBackNUDPServer.c", "GoBackNUDPClient.c"]),
    ("Selective Repeat TCP", ["SelectiveRepeatTCPServer.c", "SelectiveRepeatTCPClient.c"]),
    ("Selective Repeat UDP", ["SelectiveRepeatUDPServer.c", "SelectiveRepeatUDPClient.c"]),
    ("Leaky Bucket", ["LeakyBucket.c"]),
    ("Dijkstra's", ["Djikstras.c"]),
    ("Distance Vector Routing", ["DistanceVectorRouting.c"]),
]


def main():
    here = Path(".").resolve()
    script_path = Path(__file__).resolve()

    print("Available files in directory:")
    for f in sorted(here.iterdir()):
        if f.is_file() and f.resolve() != script_path:
            print(" ", f.name)

    print("\nTopics:")
    for idx, (name, _) in enumerate(TOPICS, start=1):
        print(f"{idx}. {name}")

    how_many = int(input("\nHow many programs/topics do you want to keep? "))
    chosen_indices = []
    for i in range(how_many):
        choice = int(input(f"Enter topic number #{i + 1}: "))
        if 1 <= choice <= len(TOPICS) and choice not in chosen_indices:
            chosen_indices.append(choice)

    keep_files = set()
    for idx in chosen_indices:
        _, files = TOPICS[idx - 1]
        keep_files.update(files)

    deleted = []
    for f in sorted(here.iterdir()):
        if not f.is_file() or f.resolve() == script_path:
            continue
        if f.name not in keep_files and f.suffix == ".c":
            f.unlink()
            deleted.append(f.name)

    print("\nKept files:")
    for name in sorted(keep_files):
        print(" ", name)

    print("\nDeleted files:")
    for name in deleted:
        print(" ", name)


if __name__ == "__main__":
    main()