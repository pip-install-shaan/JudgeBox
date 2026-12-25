
import {
  createContext,
  useContext,
  useState,
} from "react";

const AuthContext = createContext(null);

export function AuthProvider({ children }) {
  const [token, setToken] = useState(() =>
    sessionStorage.getItem("judgebox_token")
  );

  const isAuthenticated = Boolean(token);

  const login = (accessToken) => {
    sessionStorage.setItem("judgebox_token", accessToken);
    setToken(accessToken);
  };

  const logout = () => {
    sessionStorage.removeItem("judgebox_token");
    setToken(null);
  };

  return (
    <AuthContext.Provider
      value={{
        token,
        isAuthenticated,
        login,
        logout,
      }}
    >
      {children}
    </AuthContext.Provider>
  );
}

export function useAuth() {
  const context = useContext(AuthContext);

  if (!context) {
    throw new Error("useAuth must be used inside AuthProvider");
  }

  return context;
}
