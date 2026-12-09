# DEV LOG - 2.12.2026

## class Connection

### Krótki opis
Szablonowa klasa do obsługi połączeń, dziedziczom od niej Maestro i Node. Podstawowe funckje to ustawianie i zamykanie socketów. Przechowuje najbardziej podstawowe dane.

### createDiscovery()
Tworzy socket przystosowany do obsługi odszukowania i wysyłania danych odnajdywania w sieci
### createCommunication()
Tworzy socket przystosowany do obsługi wysyłania danych, poleceń czy komunikatów pomiędzy Maestro i Node.
### createDiscovery6()
To samo co createDiscovery() tylko IPv6
### createCommunication6()
To samo co createCommunication() tylko IPv6
### closeConnection(connectionType choosen)
Metoda zamykająca sockety o podanym typie

### getDiscoveryFD()
Getter do otrzymywania file descriptora Discovery. Jest to przydatne do późniejszego kodu.
### getCommunicationFD()
Getter do otrzymywania file descriptora Communication. Jest to przydatne do późniejszego kodu.

### getIPv4()
Ogólne getter dla IPv4 address
### getIPv6()
Ogólne getter dla IPv6 address

### Side Notes
Trzeba będzie zaprojektować klasę realizującą połączenia pomiędzy serwerem, a klientem (uprościć działanie połączeń)

Przykład:

- sendMSG(type of message, itd);
- recvMSG(type of message, itd);

## class Message

Ogólna realizacje wiadomość czego potrzebujemy od danej wiadomość. Czyli jeśli potrzebuje np. dostać informacje o wartość CPU to spodziewam się na wyjściu danych o CPU.
Trzeba będzie odszyfrowywać dane przychodzące (serialize & deserialize)

## class CPU_Message / class RAM_Message

Klasa dziedziczy po message ale ma już bardziej zawężone działanie w obszarze funkcji.

# To do list &#9989;

- Ogranąć Measto Class
    - Konstructor &#9989
    - Destructor 
    - bindConnection 
    - startListening
- FIX DESTRUCTOR Connection &#9989 - Done be rewriting all connection class

# Note to myself
- Ogranąć select(), żeby obsługiwać klikanaście połączeń jednocześnie
- Zastanowić się nad wielowątkowość, czy dałoby się rodzielić taski na różne 
- JAN idea mutex (sygnalizacja) ???
- Zastanowić się nad przechowywaniem danych
    