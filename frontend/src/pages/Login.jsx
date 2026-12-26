
import { useState } from "react";
import { Link, useLocation, useNavigate } from "react-router-dom";
import { Code2, User, Lock, ArrowLeft } from "lucide-react";
import api from "../services/api";

function Login() {
  const navigate = useNavigate();
  const location = useLocation();

  const [username, setUsername] = useState("");
  const [password, setPassword] = useState("");
  const [loading, setLoading] = useState(false);
  const [error, setError] = useState("");

  const handleSubmit = async (e) => {
    e.preventDefault();
    setError("");

    try {
      setLoading(true);

      const credentials = new URLSearchParams();
      credentials.append("username", username.trim());
      credentials.append("password", password);

      const response = await api.post(
        "/users/login",
        credentials,
        {
          headers: {
            "Content-Type": "application/x-www-form-urlencoded",
          },
        }
      );

      localStorage.setItem("access_token", response.data.access_token);

      navigate(location.state?.from || "/problems/create", {
        replace: true,
      });
    } catch (err) {
      setError(
        err.response?.data?.detail ||
        "Login failed. Please check your username and password."
      );
    } finally {
      setLoading(false);
    }
  };

  return (
    <div className="auth-page">
      <Link to="/" className="auth-back">
        <ArrowLeft size={18} /> Back to Home
      </Link>

      <div className="auth-card">
        <div className="auth-logo">
          <Code2 size={30} />
        </div>

        <h1>Welcome Back</h1>
        <p className="auth-subtitle">
          Sign in to continue your coding journey.
        </p>

        <form onSubmit={handleSubmit}>
          <label htmlFor="username">Username</label>
          <div className="auth-input">
            <User size={18} />
            <input
              id="username"
              type="text"
              placeholder="Enter your username"
              value={username}
              onChange={(e) => setUsername(e.target.value)}
              required
            />
          </div>

          <label htmlFor="password">Password</label>
          <div className="auth-input">
            <Lock size={18} />
            <input
              id="password"
              type="password"
              placeholder="Enter your password"
              value={password}
              onChange={(e) => setPassword(e.target.value)}
              required
            />
          </div>

          {error && (
            <p className="login-error" role="alert">
              {error}
            </p>
          )}

          <button
            type="submit"
            className="auth-submit"
            disabled={loading}
          >
            {loading ? "Signing In..." : "Sign In"}
          </button>
        </form>

        <p className="auth-footer">
          Don't have an account? <Link to="/register">Create Account</Link>
        </p>
      </div>
    </div>
  );
}

export default Login;
