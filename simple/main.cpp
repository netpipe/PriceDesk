#include <QApplication>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QUrl>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("BTC / LTC / DOGE CAD Prices");
    window.resize(600, 120);

    QLabel *label = new QLabel("Starting...");
        QLabel *label2 = new QLabel("Starting...");
    QPushButton *refreshButton = new QPushButton("Refresh");

    QVBoxLayout *layout = new QVBoxLayout(&window);
    layout->addWidget(label);
        layout->addWidget(label2);
    layout->addWidget(refreshButton);

    QNetworkAccessManager *network = new QNetworkAccessManager(&window);

    auto fetchPrices = [=]() {
        label->setText("Loading...");

        QUrl url("https://api.coingecko.com/api/v3/simple/price");
        url.setQuery("ids=bitcoin,litecoin,dogecoin&vs_currencies=cad,usd");

        QNetworkRequest request(url);
        request.setHeader(QNetworkRequest::UserAgentHeader, "Qt512CryptoPricesCAD/1.0");
        request.setRawHeader("Accept", "application/json");

        network->get(request);
    };

    QObject::connect(refreshButton, &QPushButton::clicked, fetchPrices);

    QObject::connect(network, &QNetworkAccessManager::finished, [=](QNetworkReply *reply) {
        if (reply->error() != QNetworkReply::NoError) {
            label->setText("Network error: " + reply->errorString());
        } else {
            QJsonParseError parseError;
            QJsonDocument doc = QJsonDocument::fromJson(reply->readAll(), &parseError);

            if (parseError.error != QJsonParseError::NoError) {
                label->setText("JSON parse error: " + parseError.errorString());
            } else {
                QJsonObject root = doc.object();

                double btc  = root.value("bitcoin").toObject().value("cad").toDouble();
                double ltc  = root.value("litecoin").toObject().value("cad").toDouble();
                double doge = root.value("dogecoin").toObject().value("cad").toDouble();

                double btc2  = root.value("bitcoin").toObject().value("usd").toDouble();
                double ltc2  = root.value("litecoin").toObject().value("usd").toDouble();
                double doge2 = root.value("dogecoin").toObject().value("usd").toDouble();

                label->setText(QString("BTC: CA$%1    LTC: CA$%2    DOGE: CA$%3")
                                   .arg(btc, 0, 'f', 2)
                                   .arg(ltc, 0, 'f', 2)
                                   .arg(doge, 0, 'f', 5));

                label2->setText(QString("BTC: $%1    LTC: CA$%2    DOGE: CA$%3")
                                   .arg(btc2, 0, 'f', 2)
                                   .arg(ltc2, 0, 'f', 2)
                                   .arg(doge2, 0, 'f', 5));
            }
        }

        reply->deleteLater();
    });

    window.show();

    // Load once on startup
    fetchPrices();

    return app.exec();
}
