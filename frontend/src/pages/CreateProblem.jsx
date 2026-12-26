
import { useState } from "react";
import { Link, useNavigate } from "react-router-dom";
import { ArrowLeft, Code2, Save } from "lucide-react";
import api from "../services/api";

function CreateProblem() {
  const navigate = useNavigate();

  const [form, setForm] = useState({
    title: "",
    description: "",
    difficulty: "Easy",
    input_data: "",
    expected_output: "",
  });

  const [loading, setLoading] = useState(false);
  const [error, setError] = useState("");

  const handleChange = (e) => {
    const { name, value } = e.target;
    setForm((current) => ({ ...current, [name]: value }));
  };

  const handleSubmit = async (e) => {
    e.preventDefault();
    setError("");

    const title = form.title.trim();
    const description = form.description.trim();
    const input = form.input_data.trim();
    const output = form.expected_output.trim();

    if (!title || !description) {
      setError("Problem title and description are required.");
      return;
    }

    if (title.length > 200) {
      setError("Problem title cannot exceed 200 characters.");
      return;
    }

    if (Boolean(input) !== Boolean(output)) {
      setError("Please provide both sample input and expected output, or leave both empty.");
      return;
    }

    const token = localStorage.getItem("access_token");

    if (!token) {
      setError("Please log in before creating a problem.");
      return;
    }

    try {
      setLoading(true);

      const response = await api.post("/problems", {
        title,
        description,
        difficulty: form.difficulty,
        input_data: form.input_data,
        expected_output: form.expected_output,
      });

      navigate(`/problems/${response.data.id}`, {
        state: { created: true },
      });
    } catch (err) {
      if (err.response?.status === 401) {
        localStorage.removeItem("access_token");
        setError("Your session has expired. Please log in again.");
      } else {
        setError(
          err.response?.data?.detail ||
          "Unable to create problem. Please try again."
        );
      }
    } finally {
      setLoading(false);
    }
  };

  return (
    <div className="platform-page">
      <div className="platform-container create-problem-container">
        <Link to="/problems" className="create-back-link">
          <ArrowLeft size={18} /> Back to Problems
        </Link>

        <div className="page-heading">
          <div>
            <span className="eyebrow">CONTRIBUTE TO JUDGEBOX</span>
            <h1>Create Programming Problem</h1>
            <p>Add a new coding challenge to the problem catalogue.</p>
          </div>
          <Code2 size={42} className="heading-icon" />
        </div>

        <form className="create-problem-form" onSubmit={handleSubmit}>
          <div className="create-form-group">
            <label htmlFor="title">Problem Title *</label>
            <input
              id="title"
              name="title"
              value={form.title}
              onChange={handleChange}
              maxLength={200}
              placeholder="e.g. Sum of Two Numbers"
              required
            />
            <small>{form.title.length}/200 characters</small>
          </div>

          <div className="create-form-group">
            <label htmlFor="description">Problem Description *</label>
            <textarea
              id="description"
              name="description"
              value={form.description}
              onChange={handleChange}
              placeholder="Explain the problem statement and requirements..."
              rows={7}
              required
            />
          </div>

          <div className="create-form-group">
            <label htmlFor="difficulty">Difficulty</label>
            <select
              id="difficulty"
              name="difficulty"
              value={form.difficulty}
              onChange={handleChange}
            >
              <option value="Easy">Easy</option>
              <option value="Medium">Medium</option>
              <option value="Hard">Hard</option>
            </select>
          </div>

          <div className="create-form-divider" />

          <div>
            <h2>Sample Test Case</h2>
            <p className="create-form-help">
              Both fields are optional. Fill in both to add a sample test case.
            </p>
          </div>

          <div className="create-form-group">
            <label htmlFor="input_data">Sample Input</label>
            <textarea
              id="input_data"
              name="input_data"
              value={form.input_data}
              onChange={handleChange}
              placeholder="Enter sample input..."
              rows={4}
            />
          </div>

          <div className="create-form-group">
            <label htmlFor="expected_output">Expected Output</label>
            <textarea
              id="expected_output"
              name="expected_output"
              value={form.expected_output}
              onChange={handleChange}
              placeholder="Enter expected output..."
              rows={4}
            />
          </div>

          {error && (
            <div className="create-form-error" role="alert">
              {error}
            </div>
          )}

          <div className="create-form-actions">
            <Link to="/problems" className="create-cancel-button">
              Cancel
            </Link>

            <button type="submit" disabled={loading}>
              <Save size={17} />
              {loading ? "Creating..." : "Create Problem"}
            </button>
          </div>
        </form>
      </div>
    </div>
  );
}

export default CreateProblem;
