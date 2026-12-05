#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <initializer_list>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
typedef SOCKET sock_t;
static void closeSock(sock_t s) { closesocket(s); }
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
typedef int sock_t;
#define INVALID_SOCKET (-1)
static void closeSock(sock_t s) { close(s); }
#endif
#include "LinguaAIGui.h"
#include "WebUI.h"
using namespace std;

static LinguaAIGui* app = nullptr;
static mutex appLock;   
static string jsonEscape(const string& s) {
    string r;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == '"') r += "\\\"";
        else if (c == '\\') r += "\\\\";
        else if (c == '\n') r += "\\n";
        else if (c == '\r') r += "\\r";
        else if (c == '\t') r += "\\t";
        else if (c < 0x20) { char b[8]; snprintf(b, sizeof b, "\\u%04x", c); r += b; }
        else r += (char)c;
    }
    return r;
}
static string fStr(const char* k, const string& v) { return string("\"") + k + "\":\"" + jsonEscape(v) + "\""; }
static string fInt(const char* k, long v) { return string("\"") + k + "\":" + to_string(v); }
static string fBool(const char* k, bool v) { return string("\"") + k + "\":" + (v ? "true" : "false"); }
static string obj(initializer_list<string> parts) {
    string r = "{";
    bool first = true;
    for (const string& p : parts) {
        if (!first) r += ",";
        r += p;
        first = false;
    }
    return r + "}";
}
static string reply(bool ok, const string& msg) { return obj({ fBool("ok", ok), fStr("msg", msg) }); }

// ------------------------------------------------------------ request parsing
static string urlDecode(const string& s) {
    string r;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '+') r += ' ';
        else if (s[i] == '%' && i + 2 < s.size() + 0 && isxdigit((unsigned char)s[i + 1]) && isxdigit((unsigned char)s[i + 2])) {
            r += (char)strtol(s.substr(i + 1, 2).c_str(), nullptr, 16);
            i += 2;
        }
        else r += s[i];
    }
    return r;
}
static map<string, string> parseForm(const string& s) {   // a=1&b=2
    map<string, string> m;
    size_t i = 0;
    while (i <= s.size()) {
        size_t amp = s.find('&', i);
        if (amp == string::npos) amp = s.size();
        string part = s.substr(i, amp - i);
        if (!part.empty()) {
            size_t eq = part.find('=');
            if (eq == string::npos) m[urlDecode(part)] = "";
            else m[urlDecode(part.substr(0, eq))] = urlDecode(part.substr(eq + 1));
        }
        i = amp + 1;
    }
    return m;
}

struct Response {
    int code;
    string type;
    string body;
};

// ------------------------------------------------------------ the API
static string cardJson(bool wrapped) {
    return obj({ fBool("ok", true), fStr("index", app->cardIndex()), fStr("word", app->cardWord()),
                 fStr("meaning", app->cardMeaning()), fBool("wrapped", wrapped) });
}
static string revJson(const string& msg) {
    return obj({ fBool("ok", true), fBool("active", true), fStr("msg", msg), fStr("index", app->revIndex()),
                 fStr("word", app->revWord()), fStr("meaning", app->revMeaning()) });
}

static string api(const string& path, map<string, string>& q, map<string, string>& f) {
    if (path == "/api/state") {
        Summary s = app->summary();
        vector<WordRow> rows = app->rows(q["prefix"]);
        string list = "[";
        for (size_t i = 0; i < rows.size(); i++) {
            if (i) list += ",";
            list += obj({ fStr("w", rows[i].text), fStr("m", rows[i].meaning), fInt("d", rows[i].difficulty),
                          fInt("l", rows[i].level), fInt("c", rows[i].correct), fInt("x", rows[i].wrong),
                          fInt("due", rows[i].due) });
        }
        list += "]";
        return obj({ fInt("day", s.day), fInt("words", s.words), fInt("mastered", s.mastered), fInt("due", s.due),
                     fInt("height", s.height), fInt("correct", s.correct), fInt("wrong", s.wrong),
                     "\"rows\":" + list });
    }
    if (path == "/api/add") {
        string w = trimText(f["word"]), m = trimText(f["meaning"]);
        int d = atoi(f["difficulty"].c_str());
        if (d < 1) d = 1;
        if (d > 5) d = 5;
        if (w.empty() || m.empty()) return reply(false, "Please enter both a word and its meaning.");
        if (w.size() > 60 || m.size() > 120) return reply(false, "That word or meaning is too long.");
        if (!app->addNew(w, m, d)) return reply(false, "That word already exists.");
        return reply(true, "Added '" + w + "' (difficulty " + to_string(d) + ").");
    }
    if (path == "/api/remove") {
        string w = trimText(f["word"]);
        if (!app->removeExisting(w)) return reply(false, "Word not found.");
        return reply(true, "Removed '" + w + "'. (Undo history was cleared.)");
    }
    if (path == "/api/stop") {
        app->endSession();
        return reply(true, "");
    }
    // ---- quiz
    if (path == "/api/quiz/start") {
        if (!app->quizStart()) return reply(false, "Add some words first.");
        return obj({ fBool("ok", true), fStr("text", app->quizQuestion()) });
    }
    if (path == "/api/quiz/answer") {
        if (!app->quizActive()) return reply(false, "No quiz is running.");
        string a = trimText(f["answer"]);
        if (a.empty()) return reply(false, "Type your answer first.");
        string fb = app->quizSubmit(a);
        bool correct = (fb == "Correct!");
        if (app->quizActive())
            return obj({ fBool("ok", true), fBool("active", true), fBool("correct", correct), fStr("feedback", fb),
                         fStr("text", app->quizQuestion()) });
        return obj({ fBool("ok", true), fBool("active", false), fBool("correct", correct), fStr("feedback", fb),
                     fStr("summary", app->quizSummary()) });
    }
    // ---- revision
    if (path == "/api/rev/start") {
        int due = app->revStart();
        if (due == 0) return reply(false, "Nothing is due for revision today (day " + to_string(app->day()) + ").");
        return revJson(to_string(due) + " word(s) due for revision.");
    }
    if (path == "/api/rev/answer") {
        if (!app->revActive()) return reply(false, "No revision session is running.");
        app->revAnswer(f["remembered"] == "1");
        if (app->revActive()) return revJson("");
        return obj({ fBool("ok", true), fBool("active", false), fStr("msg", "Revision finished.") });
    }
    // ---- flashcards
    if (path == "/api/cards/start") {
        if (!app->deckStart()) return reply(false, "Deck is empty. Add some words first.");
        return cardJson(false);
    }
    if (path == "/api/cards/next") {
        if (!app->deckActive()) return reply(false, "No flashcard deck is open.");
        bool wrapped = app->cardNext();
        return cardJson(wrapped);
    }
    // ---- tools
    if (path == "/api/recommend") return obj({ fBool("ok", true), fStr("text", app->recommendText(5)) });
    if (path == "/api/stats") return obj({ fBool("ok", true), fStr("text", app->statsText()) });
    if (path == "/api/undo") {
        string m;
        bool ok = app->undo(m);
        return reply(ok, m);
    }
    if (path == "/api/nextday") {
        app->advanceDay();
        return reply(true, "It is now day " + to_string(app->day()) + ".");
    }
    return reply(false, "Unknown request.");
}

static Response handle(const string& method, const string& target, const string& body) {
    string path = target, query;
    size_t qm = target.find('?');
    if (qm != string::npos) {
        path = target.substr(0, qm);
        query = target.substr(qm + 1);
    }
    Response r;
    r.code = 200;
    if (method == "GET" && (path == "/" || path == "/index.html")) {
        r.type = "text/html; charset=utf-8";
        r.body = webPage();
        return r;
    }
    if (path == "/favicon.ico") {
        r.code = 204;
        r.type = "text/plain";
        return r;
    }
    r.type = "application/json; charset=utf-8";
    if (path.compare(0, 5, "/api/") != 0) {
        r.code = 404;
        r.body = reply(false, "Not found.");
        return r;
    }
    map<string, string> q = parseForm(query);
    map<string, string> f = parseForm(body);
    lock_guard<mutex> guard(appLock);
    r.body = api(path, q, f);
    return r;
}

// ------------------------------------------------------------ sockets
static bool sendAll(sock_t s, const string& data) {
    size_t sent = 0;
    while (sent < data.size()) {
        int n = (int)send(s, data.data() + sent, (int)(data.size() - sent), 0);
        if (n <= 0) return false;
        sent += n;
    }
    return true;
}

static void serveClient(sock_t c) {
#ifdef _WIN32
    DWORD timeout = 5000;
    setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
#else
    timeval tv;
    tv.tv_sec = 5;
    tv.tv_usec = 0;
    setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
#endif
    string data;
    char buf[4096];
    size_t headerEnd;
    while ((headerEnd = data.find("\r\n\r\n")) == string::npos) {
        int n = (int)recv(c, buf, sizeof(buf), 0);
        if (n <= 0 || data.size() > 65536) { closeSock(c); return; }
        data.append(buf, n);
    }
    string head = data.substr(0, headerEnd);
    string body = data.substr(headerEnd + 4);

    size_t contentLength = 0;
    {
        string lower = head;
        for (size_t i = 0; i < lower.size(); i++) lower[i] = (char)tolower((unsigned char)lower[i]);
        size_t p = lower.find("content-length:");
        if (p != string::npos) contentLength = (size_t)atol(lower.c_str() + p + 15);
    }
    if (contentLength > 65536) { closeSock(c); return; }
    while (body.size() < contentLength) {
        int n = (int)recv(c, buf, sizeof(buf), 0);
        if (n <= 0) { closeSock(c); return; }
        body.append(buf, n);
    }

    istringstream line(head.substr(0, head.find("\r\n")));
    string method, target;
    line >> method >> target;

    Response r = handle(method, target, body.substr(0, contentLength));
    ostringstream out;
    out << "HTTP/1.1 " << r.code << (r.code == 200 ? " OK" : r.code == 204 ? " No Content" : " Not Found") << "\r\n"
        << "Content-Type: " << r.type << "\r\n"
        << "Content-Length: " << r.body.size() << "\r\n"
        << "Cache-Control: no-store\r\n"
        << "Connection: close\r\n\r\n";
    sendAll(c, out.str() + r.body);
    closeSock(c);
}

// ------------------------------------------------------------ start
static void addSampleWords(LinguaAIGui& a) {
    a.addNew("hola", "hello", 1);
    a.addNew("casa", "house", 1);
    a.addNew("amigo", "friend", 1);
    a.addNew("agua", "water", 1);
    a.addNew("biblioteca", "library", 3);
    a.addNew("escuela", "school", 2);
    a.addNew("comer", "eat", 2);
    a.addNew("gato", "cat", 1);
    a.addNew("queso", "cheese", 2);
    a.addNew("manana", "tomorrow", 3);
    a.addNew("libro", "book", 1);
    a.addNew("perro", "dog", 1);
    a.addNew("ventana", "window", 3);
    a.addNew("trabajo", "work", 3);
    a.addNew("zapato", "shoe", 2);
}

int main(int argc, char** argv) {
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("Could not start Winsock.\n");
        return 1;
    }
#endif
    app = new LinguaAIGui;
    addSampleWords(*app);

    sock_t server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == INVALID_SOCKET) {
        printf("Could not create a socket.\n");
        return 1;
    }
#ifndef _WIN32
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
#endif
    int port = 8080;
    if (argc > 1) port = atoi(argv[1]);
    bool bound = false;
    for (int tries = 0; tries < 11 && !bound; tries++) {
        sockaddr_in addr;
        memset(&addr, 0, sizeof(addr));
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);   // this computer only
        addr.sin_port = htons((unsigned short)(port + tries));
        if (bind(server, (sockaddr*)&addr, sizeof(addr)) == 0) {
            port += tries;
            bound = true;
        }
    }
    if (!bound || listen(server, 16) != 0) {
        printf("Could not start the server (is the port busy?).\n");
        return 1;
    }

    string url = "http://127.0.0.1:" + to_string(port) + "/";
    printf("=== LinguaAI - Intelligent Language Learning Assistant ===\n");
    printf("Server running. Open this address in your browser:\n\n    %s\n\n", url.c_str());
    printf("Close this window (or press Ctrl+C) to stop the program.\n");
#ifdef _WIN32
    string cmd = "start " + url;
    system(cmd.c_str());                                   // open the default browser
#endif

    while (true) {
        sock_t c = accept(server, nullptr, nullptr);
        if (c == INVALID_SOCKET) continue;
        thread(serveClient, c).detach();
    }
    return 0;
}
