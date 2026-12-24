
import { Link } from "react-router-dom";
import { Code2, User, Mail, Lock, ArrowLeft } from "lucide-react";

function Register() {
  return (
    <div className="auth-page">
      <Link to="/" className="auth-back">
        <ArrowLeft size={18} /> Back to Home
      </Link>

      <div className="auth-card">
        <div className="auth-logo">
          <Code2 size={30} />
        </div>

        <h1>Create Your Account</h1>
        <p className="auth-subtitle">
          Join JudgeBox and start solving coding challenges.
        </p>

        <form onSubmit={(e) => e.preventDefault()}>
          <label>Full Name</label>
          <div className="auth-input">
            <User size={18} />
            <input type="text" placeholder="Enter your full name" required />
          </div>

          <label>Email Address</label>
          <div className="auth-input">
            <Mail size={18} />
            <input type="email" placeholder="Enter your email" required />
          </div>

          <label>Password</label>
          <div className="auth-input">
            <Lock size={18} />
            <input type="password" placeholder="Create a password" required />
          </div>

          <button type="submit" className="auth-submit">
            Create Account
          </button>
        </form>

        <p className="auth-footer">
          Already have an account? <Link to="/login">Sign in</Link>
        </p>
      </div>
    </div>
  );
}

export default Register;
