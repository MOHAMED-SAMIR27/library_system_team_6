/*
 * Team Members:
 * 1. Abdallah mohamed besher 78250143
 * 2. Abdelrhman ezzat 78250131
 * 3. Mohamed samir 78250224
 * 4. Mohamed hassan hosny 78250217
 * 5. Mohamed hosny ismael 78250218
 */

#ifndef ENUMS_H
#define ENUMS_H

#include <string>
#include <iostream>

enum class BookCategory {
    SCIENCE,
    TECHNOLOGY,
    LITERATURE,
    HISTORY
};

enum class BookFormat {
    PRINTED,
    REFERENCE
};

enum class MemberType {
    STUDENT,
    FACULTY
};

enum class BorrowingStatus {
    ACTIVE,
    RETURNED
};

inline std::string bookCategoryToString(BookCategory category) {
    if (category == BookCategory::SCIENCE) {
        return "Science";
    } else if (category == BookCategory::TECHNOLOGY) {
        return "Technology";
    } else if (category == BookCategory::LITERATURE) {
        return "Literature";
    }
    return "History";
}

inline BookCategory stringToBookCategory(const std::string& str) {
    if (str == "1" || str == "SCIENCE" || str == "Science" || str == "science") {
        return BookCategory::SCIENCE;
    } else if (str == "2" || str == "TECHNOLOGY" || str == "Technology" || str == "technology") {
        return BookCategory::TECHNOLOGY;
    } else if (str == "3" || str == "LITERATURE" || str == "Literature" || str == "literature") {
        return BookCategory::LITERATURE;
    }
    return BookCategory::HISTORY;
}

inline std::string bookFormatToString(BookFormat format) {
    if (format == BookFormat::REFERENCE) {
        return "Reference";
    }
    return "Printed";
}

inline BookFormat stringToBookFormat(const std::string& str) {
    if (str == "2" || str == "REFERENCE" || str == "Reference" || str == "reference") {
        return BookFormat::REFERENCE;
    }
    return BookFormat::PRINTED;
}

inline std::string memberTypeToString(MemberType type) {
    if (type == MemberType::FACULTY) {
        return "Faculty";
    }
    return "Student";
}

inline MemberType stringToMemberType(const std::string& str) {
    if (str == "2" || str == "FACULTY" || str == "Faculty" || str == "faculty") {
        return MemberType::FACULTY;
    }
    return MemberType::STUDENT;
}

inline std::string borrowingStatusToString(BorrowingStatus status) {
    if (status == BorrowingStatus::RETURNED) {
        return "Returned";
    }
    return "Active";
}

inline BorrowingStatus stringToBorrowingStatus(const std::string& str) {
    if (str == "2" || str == "RETURNED" || str == "Returned" || str == "returned") {
        return BorrowingStatus::RETURNED;
    }
    return BorrowingStatus::ACTIVE;
}

#endif