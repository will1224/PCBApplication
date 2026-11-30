#include "readserial.h"
#include <iomanip>

ReadSerial::ReadSerial(ThreadSafeQueue &q, QObject *parent)
    : QObject{parent}, threadSafeQueue(q)
{
    std::cout << __FILE__ << "\t" << __FUNCTION__ << "\t" << __LINE__ << "\t"<<"AcquireData OBJ created"<<std::endl;
}

void ReadSerial::run(){
    HANDLE hSerial;
    DCB dcbSerialParams = {0};
    COMMTIMEOUTS timeouts = {0};

    // Open COM port
    hSerial = CreateFile(L"COM3", GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL);
    if (hSerial == INVALID_HANDLE_VALUE) {
        DWORD errCode = GetLastError();
        LPVOID lpMsgBuf;
        FormatMessage(
            FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
            NULL,
            errCode,
            MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
            (LPWSTR)&lpMsgBuf,
            0, NULL);
        std::wcerr << L"CreateFile failed: " << (LPWSTR)lpMsgBuf;
        LocalFree(lpMsgBuf);
    }

    // Configure serial port
    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);

    // Retrieve current port settings
    GetCommState(hSerial, &dcbSerialParams);

    // Config params
    dcbSerialParams.BaudRate = CBR_9600;  // or CBR_9600 if that's what the PCB uses
    dcbSerialParams.ByteSize = 8;           // 8 bits per character (standard)
    dcbSerialParams.StopBits = ONESTOPBIT;  // 1 stop bit (most common)
    dcbSerialParams.Parity   = NOPARITY;    // No parity bit (8N1 format)

    // Apply config
    if (!SetCommState(hSerial, &dcbSerialParams)) {
        std::cerr << "Failed to configure serial port.\n";
        return;
    }

    // Set timeouts
    timeouts.ReadIntervalTimeout = 50;
    timeouts.ReadTotalTimeoutConstant = 50;
    timeouts.ReadTotalTimeoutMultiplier = 10;
    SetCommTimeouts(hSerial, &timeouts);

    char readChar;
    DWORD bytesRead;
    QString buffer;

    while (read) {
        QString temp;

        if (ReadFile(hSerial, &readChar, 1, &bytesRead, NULL) && bytesRead == 1) {
            temp = QString("%1").arg(static_cast<int>(static_cast<unsigned char>(readChar)),2, 16, QLatin1Char('0')).toUpper();
        }

        //if(temp != "FB" FC FD FE FF){
        if(temp != "FF"){
            continue;
        }
        buffer += temp;

        for(int i =0; i<5; i++){
            if (ReadFile(hSerial, &readChar, 1, &bytesRead, NULL) && bytesRead == 1) {
                temp = QString("%1").arg(static_cast<int>(static_cast<unsigned char>(readChar)),2, 16, QLatin1Char('0')).toUpper();
                buffer += temp;
            }
        }

        if(checkSum(buffer)){
            threadSafeQueue.push(buffer);
            emit sampleRecv();
            buffer.clear();
        }
    }
    CloseHandle(hSerial);
}

bool ReadSerial::checkSum(QString& str){
    QByteArray byteArray = QByteArray::fromHex(str.toUtf8());
    quint16 sum = 0;
    for (int i = 0; i < 5; ++i) {
        sum += static_cast<quint8>(byteArray[i]);
    }
    quint8 calculated = static_cast<quint8>(sum & 0xFF);
    quint8 expected = static_cast<quint8>(byteArray[5]);

    return(calculated == expected);
}
