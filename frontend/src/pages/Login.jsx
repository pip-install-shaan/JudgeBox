
import { Link } from "react-router-dom";
import { Code2, Mail, Lock, ArrowLeft } from "lucide-react";

function Login() {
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

        <form onSubmit={(e) => e.preventDefault()}>
          <label>Email Address</label>
          <div className="auth-input">
            <Mail size={18} />
            <input
              type="email"
              placeholder="Enter your email"
              required
            />
          </div>

          <label>Password</label>
          <div className="auth-input">
            <Lock size={18} />
            <input
              type="password"
              placeholder="Enter your password"
              required
            />
          </div>

          <button type="submit" className="auth-submit">
            Sign In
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
