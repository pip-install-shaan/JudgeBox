
import { useState } from "react";
import { Search, Code2, CheckCircle2, Circle } from "lucide-react";

const problems = [
  { id: 1, title: "Two Sum", difficulty: "Easy", topic: "Arrays" },
  { id: 2, title: "Reverse a String", difficulty: "Easy", topic: "Strings" },
  { id: 3, title: "Binary Search", difficulty: "Medium", topic: "Searching" },
  { id: 4, title: "Merge Two Sorted Lists", difficulty: "Medium", topic: "Linked Lists" },
  { id: 5, title: "Longest Substring Without Repeating Characters", difficulty: "Hard", topic: "Strings" },
];

function Problems() {
  const [search, setSearch] = useState("");
  const [filter, setFilter] = useState("All");

  const filteredProblems = problems.filter((problem) => {
    const matchesSearch = problem.title.toLowerCase().includes(search.toLowerCase());
    const matchesFilter = filter === "All" || problem.difficulty === filter;
    return matchesSearch && matchesFilter;
  });

  return (
    <div className="platform-page">
      <div className="platform-container">
        <div className="page-heading">
          <div>
            <span className="eyebrow">PRACTICE AND IMPROVE</span>
            <h1>Programming Problems</h1>
            <p>Sharpen your skills with coding challenges in C and C++.</p>
          </div>
          <Code2 size={42} className="heading-icon" />
        </div>

        <div className="problem-toolbar">
          <div className="search-box">
            <Search size={19} />
            <input
              value={search}
              onChange={(e) => setSearch(e.target.value)}
              placeholder="Search problems..."
            />
          </div>

          <select value={filter} onChange={(e) => setFilter(e.target.value)}>
            <option>All</option>
            <option>Easy</option>
            <option>Medium</option>
            <option>Hard</option>
          </select>
        </div>

        <div className="problem-table">
          <div className="problem-row problem-header">
            <span>Status</span>
            <span>Problem</span>
            <span>Topic</span>
            <span>Difficulty</span>
          </div>

          {filteredProblems.map((problem) => (
            <div className="problem-row" key={problem.id}>
              <span className="problem-status">
                <Circle size={17} />
              </span>
              <span className="problem-title">
                {problem.id}. {problem.title}
              </span>
              <span className="problem-topic">{problem.topic}</span>
              <span className={`difficulty ${problem.difficulty.toLowerCase()}`}>
                {problem.difficulty}
              </span>
            </div>
          ))}

          {filteredProblems.length === 0 && (
            <p className="empty-state">No problems found.</p>
          )}
        </div>
      </div>
    </div>
  );
}

export default Problems;
