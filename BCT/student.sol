// SPDX-License-Identifier: MIT
pragma solidity ^0.8.20;

contract StudentData {

    // Structure to store student details
    struct Student {
        uint rollNo;
        string name;
        uint age;
    }

    // Array to store multiple students
    Student[] public students;

    // Event for fallback function
    event FallbackCalled(address sender, uint value);

    // Function to add a student
    function addStudent(
        uint _rollNo,
        string memory _name,
        uint _age
    ) public {
        students.push(Student(_rollNo, _name, _age));
    }

    // Function to get student details
    function getStudent(uint _index)
        public
        view
        returns (uint, string memory, uint)
    {
        Student memory s = students[_index];

        return (s.rollNo, s.name, s.age);
    }

    // Function to get total number of students
    function getStudentCount() public view returns (uint) {
        return students.length;
    }

    // Fallback function
    fallback() external payable {
        emit FallbackCalled(msg.sender, msg.value);
    }
}
