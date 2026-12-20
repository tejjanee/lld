
#include <iostream>
#include <string>
#include <map>
using namespace std;

class HttpRequest {
private:
    string url;
    string method;
    map<string, string> headers;
    map<string, string> queryParams;
    string body;
    int timeout;

    // Private constructor
    // Only Builder can create HttpRequest
    HttpRequest(string u, string m,
                map<string, string> h,
                map<string, string> q,
                string b, int t) {

        url = u;
        method = m;
        headers = h;
        queryParams = q;
        body = b;
        timeout = t;
    }

public:

    class Builder {
    private:
        string url;
        string method;
        map<string, string> headers;
        map<string, string> queryParams;
        string body;
        int timeout;

    public:

        // Constructor: URL is required
        Builder(string u) {
            url = u;
            method = "GET";
            timeout = 30000;
        }

        // Set HTTP method
        Builder& setMethod(string m) {
            method = m;
            return *this;
        }

        // Add header
        Builder& addHeader(string key, string value) {
            headers[key] = value;
            return *this;
        }

        // Add query parameter
        Builder& addQueryParam(string key, string value) {
            queryParams[key] = value;
            return *this;
        }

        // Set request body
        Builder& setBody(string b) {
            body = b;
            return *this;
        }

        // Set timeout
        Builder& setTimeout(int t) {
            timeout = t;
            return *this;
        }

        // Create final HttpRequest
        HttpRequest build() {
            if (url.empty()) {
                throw invalid_argument("URL is required");
            }

            return HttpRequest(
                url, method, headers,
                queryParams, body, timeout
            );
        }
    };

    void display() {
        cout << "URL: " << url << endl;
        cout << "Method: " << method << endl;
        cout << "Headers: " << headers.size() << endl;
        cout << "Query Params: " << queryParams.size() << endl;
        cout << "Body: " << body << endl;
        cout << "Timeout: " << timeout << endl;
    }
};

int main() {

    HttpRequest req = HttpRequest::Builder(
        "https://api.example.com/users"
    )
    .setMethod("POST")
    .addHeader("Authorization", "token123")
    .addQueryParam("page", "1")
    .setBody("{\"name\":\"Teja\"}")
    .setTimeout(5000)
    .build();

    req.display();

    return 0;
}
