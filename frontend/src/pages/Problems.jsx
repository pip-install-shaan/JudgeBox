
import { useEffect, useState } from "react";
import { Link } from "react-router-dom";
import { Search, Code2, Circle, RefreshCw } from "lucide-react";
import api from "../services/api";

function Problems() {
  const [problems, setProblems] = useState([]);
  const [search, setSearch] = useState("");
  const [filter, setFilter] = useState("All");
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState("");

  useEffect(() => {
    let active = true;

    api
      .get("/problems")
      .then((response) => {
        if (!Array.isArray(response.data)) {
          throw new Error("Invalid response received from the server.");
        }

        if (active) {
          setProblems(response.data);
          setError("");
        }
      })
      .catch((err) => {
        if (active) {
          setError(
            err.response?.data?.detail ||
              err.message ||
              "Unable to load problems. Please try again."
          );
        }
      })
      .finally(() => {
        if (active) {
          setLoading(false);
        }
      });

    return () => {
      active = false;
    };
  }, []);

  const handleRetry = async () => {
    try {
      setLoading(true);
      setError("");

      const response = await api.get("/problems");

      if (!Array.isArray(response.data)) {
        throw new Error("Invalid response received from the server.");
      }

      setProblems(response.data);
    } catch (err) {
      setError(
        err.response?.data?.detail ||
          err.message ||
          "Unable to load problems. Please try again."
      );
    } finally {
      setLoading(false);
    }
  };

  const filteredProblems = problems.filter((problem) => {
    const matchesSearch = problem.title
      .toLowerCase()
      .includes(search.toLowerCase());

    const matchesFilter =
      filter === "All" ||
      problem.difficulty.toLowerCase() === filter.toLowerCase();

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

          <select
            value={filter}
            onChange={(e) => setFilter(e.target.value)}
          >
            <option value="All">All</option>
            <option value="Easy">Easy</option>
            <option value="Medium">Medium</option>
            <option value="Hard">Hard</option>
          </select>
        </div>

        {loading && (
          <p className="empty-state">Loading problems...</p>
        )}

        {!loading && error && (
          <div className="empty-state" role="alert">
            <p>{error}</p>

            <button type="button" onClick={handleRetry}>
              <RefreshCw size={16} /> Try Again
            </button>
          </div>
        )}

        {!loading && !error && problems.length === 0 && (
          <p className="empty-state">
            No programming problems are available yet.
          </p>
        )}

        {!loading && !error && problems.length > 0 && (
          <div className="problem-table">
            <div className="problem-row problem-header">
              <span>Status</span>
              <span>Problem</span>
              <span>Difficulty</span>
            </div>

            {filteredProblems.map((problem) => (
              <Link
                to={`/problems/${problem.id}`}
                className="problem-row"
                key={problem.id}
              >
                <span className="problem-status">
                  <Circle size={17} />
                </span>

                <span className="problem-title">
                  {problem.id}. {problem.title}
                </span>

                <span
                  className={`difficulty ${problem.difficulty.toLowerCase()}`}
                >
                  {problem.difficulty}
                </span>
              </Link>
            ))}

            {filteredProblems.length === 0 && (
              <p className="empty-state">
                No problems match your search.
              </p>
            )}
          </div>
        )}
      </div>
    </div>
  );
}

export default Problems;
