#pragma once

#include "../Main Class (Singleton DP Impli. Here)/ParkingLotSystem.cpp"
#include "../VehicleTypes/Bike.cpp"
#include "../VehicleTypes/Car.cpp"
#include "../VehicleTypes/Truck.cpp"
#include "../VehicleTypes/Van.cpp"

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

class HttpServer {
private:
#ifdef _WIN32
    typedef SOCKET SocketHandle;
    static const SocketHandle InvalidSocket = INVALID_SOCKET;

    static void closeSocket(SocketHandle socket) {
        closesocket(socket);
    }
#else
    typedef int SocketHandle;
    static const SocketHandle InvalidSocket = -1;

    static void closeSocket(SocketHandle socket) {
        close(socket);
    }
#endif

    struct HttpRequest {
        std::string method;
        std::string path;
        std::string body;
        std::map<std::string, std::string> headers;
    };

    static const std::size_t MaximumHeaderBytes = 8192;
    static const std::size_t MaximumBodyBytes = 16384;

    ParkingLotSystem& parkingLot;
    int port;
    std::string html;
#ifdef _WIN32
    bool winsockStarted;
#endif

    static std::string trim(const std::string& value) {
        const std::string whitespace = " \t\r\n";
        const std::size_t begin = value.find_first_not_of(whitespace);
        if (begin == std::string::npos) {
            return std::string();
        }
        const std::size_t end = value.find_last_not_of(whitespace);
        return value.substr(begin, end - begin + 1);
    }

    static std::string lowercase(std::string value) {
        std::transform(
            value.begin(),
            value.end(),
            value.begin(),
            [](unsigned char character) {
                return static_cast<char>(std::tolower(character));
            }
        );
        return value;
    }

    static std::string jsonEscape(const std::string& value) {
        std::ostringstream escaped;
        for (unsigned char character : value) {
            switch (character) {
            case '"':
                escaped << "\\\"";
                break;
            case '\\':
                escaped << "\\\\";
                break;
            case '\b':
                escaped << "\\b";
                break;
            case '\f':
                escaped << "\\f";
                break;
            case '\n':
                escaped << "\\n";
                break;
            case '\r':
                escaped << "\\r";
                break;
            case '\t':
                escaped << "\\t";
                break;
            default:
                if (character < 0x20) {
                    const char hex[] = "0123456789abcdef";
                    escaped << "\\u00"
                            << hex[(character >> 4) & 0x0f]
                            << hex[character & 0x0f];
                } else {
                    escaped << static_cast<char>(character);
                }
            }
        }
        return escaped.str();
    }

    static std::string errorJson(const std::string& message) {
        return std::string("{\"error\":\"") + jsonEscape(message) + "\"}";
    }

    static bool sendAll(SocketHandle socket, const std::string& data) {
        std::size_t sent = 0;
        while (sent < data.size()) {
            const std::size_t remaining = data.size() - sent;
            const int chunk = static_cast<int>(
                std::min(
                    remaining,
                    static_cast<std::size_t>(
                        (std::numeric_limits<int>::max)()
                    )
                )
            );
            const int result = send(
                socket,
                data.data() + sent,
                chunk,
                0
            );
            if (result <= 0) {
                return false;
            }
            sent += static_cast<std::size_t>(result);
        }
        return true;
    }

    static void sendResponse(
        SocketHandle socket,
        int status,
        const std::string& reason,
        const std::string& contentType,
        const std::string& body
    ) {
        std::ostringstream response;
        response << "HTTP/1.1 " << status << ' ' << reason << "\r\n"
                 << "Content-Type: " << contentType << "\r\n"
                 << "Content-Length: " << body.size() << "\r\n"
                 << "Cache-Control: no-store\r\n"
                 << "Connection: close\r\n"
                 << "X-Content-Type-Options: nosniff\r\n"
                 << "Content-Security-Policy: default-src 'self'; style-src 'self' 'unsafe-inline'; script-src 'self' 'unsafe-inline'\r\n"
                 << "\r\n"
                 << body;
        sendAll(socket, response.str());
    }

    static bool decodeFormComponent(
        const std::string& source,
        std::string& destination
    ) {
        destination.clear();
        for (std::size_t index = 0; index < source.size(); ++index) {
            const char character = source[index];
            if (character == '+') {
                destination.push_back(' ');
            } else if (character == '%') {
                if (index + 2 >= source.size()) {
                    return false;
                }
                const int high = hexValue(source[index + 1]);
                const int low = hexValue(source[index + 2]);
                if (high < 0 || low < 0) {
                    return false;
                }
                destination.push_back(
                    static_cast<char>((high << 4) | low)
                );
                index += 2;
            } else {
                destination.push_back(character);
            }
        }
        return true;
    }

    static int hexValue(char character) {
        if (character >= '0' && character <= '9') {
            return character - '0';
        }
        if (character >= 'a' && character <= 'f') {
            return character - 'a' + 10;
        }
        if (character >= 'A' && character <= 'F') {
            return character - 'A' + 10;
        }
        return -1;
    }

    static std::map<std::string, std::string> parseForm(
        const std::string& body
    ) {
        std::map<std::string, std::string> fields;
        std::size_t start = 0;
        while (start <= body.size()) {
            const std::size_t separator = body.find('&', start);
            const std::size_t end =
                separator == std::string::npos ? body.size() : separator;
            const std::string pair = body.substr(start, end - start);
            if (!pair.empty()) {
                const std::size_t equals = pair.find('=');
                const std::string encodedKey = pair.substr(0, equals);
                const std::string encodedValue =
                    equals == std::string::npos
                        ? std::string()
                        : pair.substr(equals + 1);
                std::string key;
                std::string value;
                if (!decodeFormComponent(encodedKey, key) ||
                    !decodeFormComponent(encodedValue, value) ||
                    key.empty()) {
                    throw std::invalid_argument("Malformed form data.");
                }
                if (!fields.emplace(key, value).second) {
                    throw std::invalid_argument(
                        "Duplicate form field: " + key
                    );
                }
            }
            if (separator == std::string::npos) {
                break;
            }
            start = separator + 1;
        }
        return fields;
    }

    static const std::string& requiredField(
        const std::map<std::string, std::string>& fields,
        const std::string& name
    ) {
        const auto value = fields.find(name);
        if (value == fields.end() || value->second.empty()) {
            throw std::invalid_argument("Missing required field: " + name);
        }
        return value->second;
    }

    static int parseInteger(
        const std::string& value,
        const std::string& name
    ) {
        errno = 0;
        char* end = nullptr;
        const long parsed = std::strtol(value.c_str(), &end, 10);
        if (errno == ERANGE ||
            end == value.c_str() ||
            *end != '\0' ||
            parsed < 1 ||
            parsed > (std::numeric_limits<int>::max)()) {
            throw std::invalid_argument("Invalid " + name + ".");
        }
        return static_cast<int>(parsed);
    }

    static double parseDouble(
        const std::string& value,
        const std::string& name
    ) {
        errno = 0;
        char* end = nullptr;
        const double parsed = std::strtod(value.c_str(), &end);
        if (errno == ERANGE ||
            end == value.c_str() ||
            *end != '\0' ||
            !std::isfinite(parsed)) {
            throw std::invalid_argument("Invalid " + name + ".");
        }
        return parsed;
    }

    static bool parseBoolean(const std::string& value) {
        if (value == "true" || value == "1" || value == "on") {
            return true;
        }
        if (value == "false" || value == "0" || value.empty()) {
            return false;
        }
        throw std::invalid_argument("Invalid handicapped permit value.");
    }

    static std::string normalizedPlate(const std::string& plate) {
        const std::string value = trim(plate);
        if (value.empty() || value.size() > 24) {
            throw std::invalid_argument(
                "License plate must contain 1 to 24 characters."
            );
        }
        for (unsigned char character : value) {
            if (!std::isalnum(character) &&
                character != '-' &&
                character != ' ') {
                throw std::invalid_argument(
                    "License plate may contain only letters, digits, spaces, and hyphens."
                );
            }
        }
        std::string normalized = value;
        std::transform(
            normalized.begin(),
            normalized.end(),
            normalized.begin(),
            [](unsigned char character) {
                return static_cast<char>(std::toupper(character));
            }
        );
        return normalized;
    }

    static std::unique_ptr<IVehicle> createVehicle(
        const std::string& type,
        const std::string& plate,
        bool handicappedPermit
    ) {
        if (type == "Car") {
            return std::unique_ptr<IVehicle>(
                new Car(plate, handicappedPermit)
            );
        }
        if (type == "Motorcycle") {
            return std::unique_ptr<IVehicle>(
                new Bike(plate, handicappedPermit)
            );
        }
        if (type == "Truck") {
            return std::unique_ptr<IVehicle>(
                new Truck(plate, handicappedPermit)
            );
        }
        if (type == "Van") {
            return std::unique_ptr<IVehicle>(
                new Van(plate, handicappedPermit)
            );
        }
        throw std::invalid_argument("Unsupported vehicle type.");
    }

    static std::string readUiFile() {
        const char* candidates[] = {
            "ui/index.html",
            "../ui/index.html",
            "../../ui/index.html"
        };
        for (const char* path : candidates) {
            std::ifstream file(path, std::ios::binary);
            if (file) {
                return std::string(
                    std::istreambuf_iterator<char>(file),
                    std::istreambuf_iterator<char>()
                );
            }
        }
        throw std::runtime_error(
            "Could not find ui/index.html. Run from the project or build directory."
        );
    }

    static std::size_t parseContentLength(
        const std::map<std::string, std::string>& headers
    ) {
        const auto contentLength = headers.find("content-length");
        if (contentLength == headers.end()) {
            return 0;
        }

        errno = 0;
        char* end = nullptr;
        const unsigned long long parsed =
            std::strtoull(contentLength->second.c_str(), &end, 10);
        if (errno == ERANGE ||
            end == contentLength->second.c_str() ||
            *end != '\0' ||
            parsed > MaximumBodyBytes) {
            throw std::invalid_argument("Request body is too large or invalid.");
        }
        return static_cast<std::size_t>(parsed);
    }

    static HttpRequest readRequest(SocketHandle socket) {
        std::string raw;
        std::size_t headerEnd = std::string::npos;
        std::size_t contentLength = 0;
        bool headersParsed = false;
        char buffer[4096];

        while (true) {
            const int received = recv(socket, buffer, sizeof(buffer), 0);
            if (received <= 0) {
                throw std::runtime_error("Client disconnected during request.");
            }
            raw.append(buffer, static_cast<std::size_t>(received));
            if (raw.size() > MaximumHeaderBytes + MaximumBodyBytes) {
                throw std::invalid_argument("HTTP request exceeds size limit.");
            }

            if (!headersParsed) {
                headerEnd = raw.find("\r\n\r\n");
                if (headerEnd == std::string::npos) {
                    if (raw.size() > MaximumHeaderBytes) {
                        throw std::invalid_argument("HTTP headers are too large.");
                    }
                    continue;
                }

                if (headerEnd > MaximumHeaderBytes) {
                    throw std::invalid_argument("HTTP headers are too large.");
                }

                HttpRequest request;
                std::istringstream headerStream(raw.substr(0, headerEnd));
                std::string line;
                if (!std::getline(headerStream, line)) {
                    throw std::invalid_argument("Missing HTTP request line.");
                }
                line = trim(line);
                std::istringstream requestLine(line);
                std::string version;
                requestLine >> request.method >> request.path >> version;
                if (request.method.empty() ||
                    request.path.empty() ||
                    version.compare(0, 5, "HTTP/") != 0) {
                    throw std::invalid_argument("Malformed HTTP request line.");
                }

                while (std::getline(headerStream, line)) {
                    if (!line.empty() && line[line.size() - 1] == '\r') {
                        line.erase(line.size() - 1);
                    }
                    const std::size_t colon = line.find(':');
                    if (colon == std::string::npos) {
                        throw std::invalid_argument("Malformed HTTP header.");
                    }
                    const std::string key =
                        lowercase(trim(line.substr(0, colon)));
                    const std::string value = trim(line.substr(colon + 1));
                    if (!request.headers.emplace(key, value).second) {
                        throw std::invalid_argument("Duplicate HTTP header.");
                    }
                }

                if (request.headers.find("transfer-encoding") !=
                    request.headers.end()) {
                    throw std::invalid_argument(
                        "Transfer-encoded requests are not supported."
                    );
                }
                contentLength = parseContentLength(request.headers);
                headersParsed = true;
            }

            if (headersParsed &&
                raw.size() >= headerEnd + 4 + contentLength) {
                HttpRequest request;
                std::istringstream headerStream(raw.substr(0, headerEnd));
                std::string line;
                std::getline(headerStream, line);
                line = trim(line);
                std::istringstream requestLine(line);
                std::string version;
                requestLine >> request.method >> request.path >> version;

                while (std::getline(headerStream, line)) {
                    if (!line.empty() && line[line.size() - 1] == '\r') {
                        line.erase(line.size() - 1);
                    }
                    const std::size_t colon = line.find(':');
                    const std::string key =
                        lowercase(trim(line.substr(0, colon)));
                    request.headers.emplace(
                        key,
                        trim(line.substr(colon + 1))
                    );
                }
                request.body = raw.substr(headerEnd + 4, contentLength);
                return request;
            }
        }
    }

    bool originAllowed(const HttpRequest& request) const {
        const auto origin = request.headers.find("origin");
        if (origin == request.headers.end()) {
            return true;
        }

        std::ostringstream loopbackOrigin;
        loopbackOrigin << "http://127.0.0.1:" << port;
        std::ostringstream localhostOrigin;
        localhostOrigin << "http://localhost:" << port;
        return origin->second == loopbackOrigin.str() ||
            origin->second == localhostOrigin.str();
    }

    std::string stateJson() const {
        const std::vector<ParkingSpotStatus> spots =
            parkingLot.getSpotStatuses();
        const std::vector<ActiveTicketStatus> tickets =
            parkingLot.getActiveTicketStatuses();
        std::ostringstream json;
        json.precision(12);
        json << "{\"capacity\":" << parkingLot.capacity()
             << ",\"occupied\":" << parkingLot.occupied()
             << ",\"free\":" << parkingLot.capacity() - parkingLot.occupied()
             << ",\"occupancyRatio\":" << parkingLot.occupancyRatio()
             << ",\"isFull\":" << (parkingLot.isFull() ? "true" : "false")
             << ",\"spots\":[";
        for (std::size_t index = 0; index < spots.size(); ++index) {
            if (index != 0) {
                json << ',';
            }
            json << "{\"id\":" << spots[index].id
                 << ",\"type\":\""
                 << parkingSpotTypeName(spots[index].type)
                 << "\",\"occupied\":"
                 << (spots[index].occupied ? "true" : "false") << '}';
        }
        json << "],\"activeTickets\":[";
        for (std::size_t index = 0; index < tickets.size(); ++index) {
            if (index != 0) {
                json << ',';
            }
            json << "{\"ticketNumber\":" << tickets[index].ticketNumber
                 << ",\"spotId\":" << tickets[index].spotId
                 << ",\"licensePlate\":\""
                 << jsonEscape(tickets[index].licensePlate)
                 << "\",\"vehicleType\":\""
                 << vehicleTypeName(tickets[index].vehicleType)
                 << "\",\"entryTime\":" << tickets[index].entryTime
                 << ",\"hourlyRate\":" << tickets[index].hourlyRate << '}';
        }
        json << "]}";
        return json.str();
    }

    void dispatch(SocketHandle socket, const HttpRequest& request) {
        if (!originAllowed(request)) {
            sendResponse(
                socket,
                403,
                "Forbidden",
                "application/json; charset=utf-8",
                errorJson("Origin is not allowed.")
            );
            return;
        }

        const std::size_t query = request.path.find('?');
        const std::string path = request.path.substr(0, query);
        if (request.method == "GET" &&
            (path == "/" || path == "/index.html")) {
            sendResponse(
                socket,
                200,
                "OK",
                "text/html; charset=utf-8",
                html
            );
            return;
        }
        if (request.method == "GET" && path == "/api/state") {
            sendResponse(
                socket,
                200,
                "OK",
                "application/json; charset=utf-8",
                stateJson()
            );
            return;
        }
        if (request.method == "POST" && path == "/api/entry") {
            handleEntry(socket, request.body);
            return;
        }
        if (request.method == "POST" && path == "/api/exit") {
            handleExit(socket, request.body);
            return;
        }

        sendResponse(
            socket,
            404,
            "Not Found",
            "application/json; charset=utf-8",
            errorJson("Route not found.")
        );
    }

    void handleEntry(SocketHandle socket, const std::string& body) {
        const std::map<std::string, std::string> fields = parseForm(body);
        const std::string plate = normalizedPlate(
            requiredField(fields, "licensePlate")
        );
        const std::string vehicleType =
            requiredField(fields, "vehicleType");
        const bool permit = parseBoolean(
            fields.count("handicappedPermit")
                ? fields.at("handicappedPermit")
                : std::string()
        );
        const int entranceId = parseInteger(
            requiredField(fields, "entranceId"),
            "entrance ID"
        );
        const double eventMultiplier = parseDouble(
            requiredField(fields, "eventMultiplier"),
            "event multiplier"
        );
        if (eventMultiplier < 1.0 || eventMultiplier > 3.0) {
            throw std::invalid_argument(
                "Event multiplier must be between 1.0 and 3.0."
            );
        }

        std::unique_ptr<IVehicle> vehicle =
            createVehicle(vehicleType, plate, permit);
        ParkingTicket& ticket = parkingLot.issueTicket(
            entranceId,
            *vehicle,
            std::time(nullptr),
            eventMultiplier,
            PricingMode::AI
        );

        std::ostringstream json;
        json.precision(12);
        json << "{\"ticketNumber\":" << ticket.getTicketNumber()
             << ",\"spotId\":" << ticket.getParkingSpotId()
             << ",\"hourlyRate\":" << ticket.getHourlyRateAtEntry()
             << ",\"occupancyRatio\":" << parkingLot.occupancyRatio()
             << '}';
        sendResponse(
            socket,
            201,
            "Created",
            "application/json; charset=utf-8",
            json.str()
        );
    }

    void handleExit(SocketHandle socket, const std::string& body) {
        const std::map<std::string, std::string> fields = parseForm(body);
        const int ticketNumber = parseInteger(
            requiredField(fields, "ticketNumber"),
            "ticket number"
        );
        const int exitId = parseInteger(
            requiredField(fields, "exitId"),
            "exit ID"
        );
        const double cashTendered = parseDouble(
            requiredField(fields, "cashTendered"),
            "cash tendered"
        );
        if (cashTendered < 0.0) {
            throw std::invalid_argument("Cash tendered cannot be negative.");
        }

        double amountDue = 0.0;
        double changeDue = 0.0;
        const bool paid = parkingLot.processCashExit(
            exitId,
            ticketNumber,
            std::time(nullptr),
            cashTendered,
            amountDue,
            changeDue
        );

        std::ostringstream json;
        json.precision(12);
        if (!paid) {
            json << "{\"error\":\"Cash tendered is insufficient.\","
                 << "\"amountDue\":" << amountDue << '}';
            sendResponse(
                socket,
                402,
                "Payment Required",
                "application/json; charset=utf-8",
                json.str()
            );
            return;
        }

        json << "{\"ticketNumber\":" << ticketNumber
             << ",\"amountDue\":" << amountDue
             << ",\"changeDue\":" << changeDue
             << ",\"paid\":true}";
        sendResponse(
            socket,
            200,
            "OK",
            "application/json; charset=utf-8",
            json.str()
        );
    }

    void handleClient(SocketHandle socket) {
        try {
            const HttpRequest request = readRequest(socket);
            dispatch(socket, request);
        } catch (const std::invalid_argument& error) {
            sendResponse(
                socket,
                400,
                "Bad Request",
                "application/json; charset=utf-8",
                errorJson(error.what())
            );
        } catch (const std::out_of_range& error) {
            sendResponse(
                socket,
                404,
                "Not Found",
                "application/json; charset=utf-8",
                errorJson(error.what())
            );
        } catch (const std::logic_error& error) {
            sendResponse(
                socket,
                409,
                "Conflict",
                "application/json; charset=utf-8",
                errorJson(error.what())
            );
        } catch (const std::exception& error) {
            sendResponse(
                socket,
                500,
                "Internal Server Error",
                "application/json; charset=utf-8",
                errorJson(error.what())
            );
        }
    }

public:
    HttpServer(ParkingLotSystem& lot, int serverPort)
        : parkingLot(lot),
          port(serverPort),
#ifdef _WIN32
          winsockStarted(false)
#endif
    {
        if (port < 1 || port > 65535) {
            throw std::invalid_argument("HTTP port must be between 1 and 65535.");
        }
        html = readUiFile();
#ifdef _WIN32
        WSADATA data;
        if (WSAStartup(MAKEWORD(2, 2), &data) != 0) {
            throw std::runtime_error("Could not initialize Winsock.");
        }
        winsockStarted = true;
#endif
    }

    ~HttpServer() {
#ifdef _WIN32
        if (winsockStarted) {
            WSACleanup();
        }
#endif
    }

    void run() {
        const SocketHandle serverSocket =
            socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (serverSocket == InvalidSocket) {
            throw std::runtime_error("Could not create HTTP server socket.");
        }

        sockaddr_in address = {};
        address.sin_family = AF_INET;
        address.sin_port = htons(static_cast<unsigned short>(port));
        address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

        if (bind(
                serverSocket,
                reinterpret_cast<const sockaddr*>(&address),
                sizeof(address)
            ) != 0) {
            closeSocket(serverSocket);
            throw std::runtime_error(
                "Could not bind to 127.0.0.1:" + std::to_string(port) +
                ". The port may already be in use."
            );
        }
        if (listen(serverSocket, 16) != 0) {
            closeSocket(serverSocket);
            throw std::runtime_error("Could not start listening for HTTP requests.");
        }

        std::cout << "Parking UI listening at http://127.0.0.1:"
                  << port << std::endl;

        while (true) {
#ifdef _WIN32
            int addressLength = sizeof(address);
#else
            socklen_t addressLength = sizeof(address);
#endif
            const SocketHandle client = accept(
                serverSocket,
                reinterpret_cast<sockaddr*>(&address),
                &addressLength
            );
            if (client == InvalidSocket) {
                closeSocket(serverSocket);
                throw std::runtime_error("Accepting an HTTP client failed.");
            }
            handleClient(client);
            closeSocket(client);
        }
    }
};
