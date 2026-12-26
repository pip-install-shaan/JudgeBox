import { useEffect, useState } from "react";
import { Link, useParams } from "react-router-dom";
import { ArrowLeft, Code2, RefreshCw } from "lucide-react";
import api from "../services/api";

function ProblemDetails() {
  const { problemId } = useParams();

  const [problem, setProblem] = useState(null);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState("");

  useEffect(() => {
    let active = true;
    setLoading(true);
    setProblem(null);
    setError("");
    api
      .get(`/problems/${problemId}`)
      .then((response) => {
        if (active) {
          setProblem(response.data);
          setError("");
        }
      })
      .catch((err) => {
        if (active) {
          setProblem(null);
          setError(
            err.response?.data?.detail ||
              "Unable to load problem details. Please try again."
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
  }, [problemId]);

  const handleRetry = async () => {
    try {
      setLoading(true);
      setError("");

      const response = await api.get(`/problems/${problemId}`);
      setProblem(response.data);
    } catch (err) {
      setProblem(null);
      setError(
        err.response?.data?.detail ||
          "Unable to load problem details. Please try again."
      );
    } finally {
      setLoading(false);
    }
  };

  return (
    <div className="platform-page">
      <div className="platform-container">
       <Link to="/problems" className="problem-back">
          <ArrowLeft size={18} /> Back to Problems
        </Link>

        {loading && (
          <p className="empty-state">Loading problem details...</p>
        )}

        {!loading && error && (
          <div className="empty-state" role="alert">
            <p>{error}</p>
            <button type="button" onClick={handleRetry}>
              <RefreshCw size={16} /> Try Again
            </button>
          </div>
        )}

        {!loading && !error && problem && (
          <div className="problem-details">
            <div className="page-heading">
              <div>
                <span className="eyebrow">PROGRAMMING CHALLENGE</span>
                <h1>{problem.title}</h1>
                <span
                  className={`difficulty ${problem.difficulty.toLowerCase()}`}
                >
                  {problem.difficulty}
                </span>
              </div>

              <Code2 size={42} className="heading-icon" />
            </div>

            <section className="problem-description">
              <h2>Problem Description</h2>
              <p>{problem.description}</p>
            </section>

            <div className="problem-actions">
              <Link
                to={`/problems/${problem.id}/solve`}
                className="auth-submit"
              >
                Solve Problem
              </Link>
            </div>
          </div>
        )}
      </div>
    </div>
  );
}

export default ProblemDetails;
