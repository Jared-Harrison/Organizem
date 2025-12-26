#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <QTemporaryDir>
#include <QFile>
#include <QDir>

#include "FileSearcher.h"
#include "SearchCriteriaBuilder.h"
#include "IFileSystem.h"

using namespace testing;


MATCHER_P(FileNameIs, name, "") {
    return arg.fileName() == name;
}

class FileSearcherTest : public Test {
protected:
    QTemporaryDir tempDir;
    FileSearcher searcher;

    void createDummyFile(const QString& relativePath) {
        QString fullPath = tempDir.filePath(relativePath);

        QFileInfo fileInfo(fullPath);
        QDir().mkpath(fileInfo.absolutePath());

        QFile file(fullPath);
        if (file.open(QIODevice::WriteOnly)) {
            file.write("dummy content");
            file.close();
        }
    }
};

// Test 1: Search by Name (Non-Recursive)
TEST_F(FileSearcherTest, SearchFindsFilesByName) {
    createDummyFile("target_file.txt");
    createDummyFile("ignore_me.cpp");
    createDummyFile("random.log");

    SearchCriteriaBuilder::SearchCriteria params;
    params.searchTerm = "target";
    params.caseSensitive = false;
    params.searchSubdirectories = false;
    params.minSize = -1;
    params.maxSize = -1;

    QList<QFileInfo> results = searcher.search(tempDir.path(), params);

    ASSERT_THAT(results, SizeIs(1));
    EXPECT_THAT(results[0], FileNameIs("target_file.txt"));
}

// Test 2: Recursive Search
TEST_F(FileSearcherTest, SearchRecursiveFindsDeepFiles) {
    createDummyFile("root_file.cpp");
    createDummyFile("subdir/deep_file.cpp");

    SearchCriteriaBuilder::SearchCriteria params;
    params.extensions = {".cpp"};
    params.searchSubdirectories = true;
    params.minSize = -1;
    params.maxSize = -1;

    QList<QFileInfo> results = searcher.search(tempDir.path(), params);

    ASSERT_THAT(results, SizeIs(2));
    EXPECT_THAT(results, UnorderedElementsAre(
                             FileNameIs("root_file.cpp"),
                             FileNameIs("deep_file.cpp")
                             ));
}

// Test 3: Edge Case - No Matches
TEST_F(FileSearcherTest, SearchReturnsEmptyIfNoMatches) {
    createDummyFile("data.txt");

    SearchCriteriaBuilder::SearchCriteria params;
    params.searchTerm = "missing";
    params.searchSubdirectories = false;
    params.minSize = -1;
    params.maxSize = -1;

    QList<QFileInfo> results = searcher.search(tempDir.path(), params);

    EXPECT_TRUE(results.isEmpty());
}


// Mock filesystem used ONLY for interaction testing
class MockFileSystem : public IFileSystem {
public:
    MOCK_METHOD(QList<QFileInfo>, listFiles, (const QString& path), (override));
};

TEST(FileSearcherMockTest, CallsFileSystemExactlyOnce) {
    MockFileSystem mockFs;

    // REQUIRED BY ASSIGNMENT: EXPECT_CALL
    EXPECT_CALL(mockFs, listFiles(_))
        .Times(1)
        .WillOnce(Return(QList<QFileInfo>{
            QFileInfo("mock_result.txt")
        }));

    FileSearcher searcher(&mockFs);

    SearchCriteriaBuilder::SearchCriteria params;
    params.minSize = -1;
    params.maxSize = -1;
    params.searchSubdirectories = false;

    QList<QFileInfo> results = searcher.search("/fake/path", params);

    ASSERT_THAT(results, SizeIs(1));
    EXPECT_THAT(results[0], FileNameIs("mock_result.txt"));
}
