
import { Link, useLocation, useNavigate } from "react-router-dom";
import { Code2, LogIn, UserPlus, LayoutDashboard, LogOut } from "lucide-react";
import { useAuth } from "../context/AuthContext";

function Navbar() {
  const location = useLocation();
  const navigate = useNavigate();
  const { isAuthenticated, logout } = useAuth();

  const navLinks = [
    { name: "Home", path: "/" },
    { name: "Problems", path: "/problems" },
    ...(isAuthenticated
      ? [
          { name: "Submissions", path: "/submissions" },
          { name: "Dashboard", path: "/dashboard" },
        ]
      : []),
  ];

  const handleLogout = () => {
    logout();
    navigate("/", { replace: true });
  };

  return (
    <nav className="navbar">
      <div className="nav-container">
        <Link to="/" className="logo">
          <Code2 size={30} />
          <span>
            Judge<span className="logo-highlight">Box</span>
          </span>
        </Link>

        <div className="nav-links">
          {navLinks.map((link) => (
            <Link
              key={link.path}
              to={link.path}
              className={location.pathname === link.path ? "active" : ""}
            >
              {link.name}
            </Link>
          ))}
        </div>

        <div className="nav-actions">
          {isAuthenticated ? (
            <button
              type="button"
              className="login-btn"
              onClick={handleLogout}
            >
              <LogOut size={17} /> Logout
            </button>
          ) : (
            <>
              <Link to="/login" className="login-btn">
                <LogIn size={17} /> Login
              </Link>

              <Link to="/register" className="register-btn">
                <UserPlus size={17} /> Get Started
              </Link>
            </>
          )}
        </div>
      </div>
    </nav>
  );
}

export default Navbar;
