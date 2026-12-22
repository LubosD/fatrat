// Multipart file names as the bundled cpp-httplib parses them. Browsers send the
// name in a quoted Content-Disposition parameter without escaping '=' or ';', so
// the parser must not split on either inside the quotes.
#include <QTest>
#include "remote/httplib.h"

class tst_httpmultipart : public QObject
{
	Q_OBJECT
private:
	static std::string filenameOf(const std::string& disposition)
	{
		httplib::Params params;
		httplib::detail::parse_disposition_params(disposition, params);
		auto it = params.find("filename");
		return it != params.end() ? it->second : std::string("<none>");
	}
private slots:
	void equalsSignInFilename()
	{
		QCOMPARE(filenameOf("form-data; name=\"file\"; filename=\"Film_(1991)_=_CSFD_45%.torrent\""),
			std::string("Film_(1991)_=_CSFD_45%.torrent"));
	}
	void semicolonInFilename()
	{
		QCOMPARE(filenameOf("form-data; name=\"file\"; filename=\"a;b.torrent\""), std::string("a;b.torrent"));
	}
	void unquotedParameters()
	{
		httplib::Params params;
		httplib::detail::parse_disposition_params("form-data;name=options", params);
		QCOMPARE(params.find("name")->second, std::string("options"));
	}
	void endToEndUpload()
	{
		httplib::Server server;
		std::string seenName, seenFile, seenData;
		server.Post("/up", [&](const httplib::Request& req, httplib::Response& res) {
			for (const auto& kv : req.form.files)
			{
				seenName = kv.first;
				seenFile = kv.second.filename;
				seenData = kv.second.content;
			}
			res.status = 204;
		});
		const int port = server.bind_to_any_port("127.0.0.1");
		QVERIFY(port > 0);
		std::thread t([&] { server.listen_after_bind(); });
		server.wait_until_ready();

		httplib::Client client("127.0.0.1", port);
		httplib::UploadFormDataItems items = {
			{ "file", "d4:spam4:eggse", "[SkT]Slunce,_seno,_erotika_(1991)(CZ)[1080p_BDRemux]_=_CSFD_45%.torrent", "application/x-bittorrent" },
		};
		auto res = client.Post("/up", items);
		server.stop();
		t.join();

		QVERIFY(res);
		QCOMPARE(res->status, 204);
		QCOMPARE(seenName, std::string("file"));
		QCOMPARE(seenFile, std::string("[SkT]Slunce,_seno,_erotika_(1991)(CZ)[1080p_BDRemux]_=_CSFD_45%.torrent"));
		QCOMPARE(seenData, std::string("d4:spam4:eggse"));
	}
};

QTEST_GUILESS_MAIN(tst_httpmultipart)
#include "tst_httpmultipart.moc"
